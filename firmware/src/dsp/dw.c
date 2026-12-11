/* SPDX-License-Identifier: GPL-3.0-only */
/* Batteria, basso e chitarra, come tools/demo.py (suono approvato) con la piastra al posto della convoluzione.
 * La piastra e' quella di Wirfahrn (ramo main, firmware/src/dsp/amb.c). */
#include "dw.h"
#include "fastmath.h"
#include "suoni.h"

#ifdef EN_HOST
#define EN_POOL
#else
#define EN_POOL __attribute__((section(".pool")))
#endif
#define SR 22050
#define FADE 264                    /* 12 ms */
_Static_assert(EN_NLINEE == N_LINEE, "linee");


/* ------------------------------------------------- la piastra (Dattorro) --- */
/* (the classics pass: the plate at half the rate, 22.05 kHz: a quarter of the engine's time halved, its memory too;
 * nothing of it above ~10 kHz was heard: its input band-limited, its damping) */
#define DS(n) (((n) * 7409 + 5000) / 10000)           /* 22050 / 29761 */
#define PRE_N 662                                    /* 30 ms */
#define EXC DS(16)
enum { L_PRE, L_IN1, L_IN2, L_IN3, L_IN4, L_APL, L_D1L, L_AP2L, L_D2L, L_APR, L_D1R, L_AP2R, L_D2R, L_N };
static const int DL_LEN[L_N] = {PRE_N, DS(142), DS(107), DS(379), DS(277), DS(672) + EXC + 2, DS(4453), DS(1800),
                                DS(3720), DS(908) + EXC + 2, DS(4217), DS(2656), DS(3163)};
#define DL_TOTAL (PRE_N + DS(142) + DS(107) + DS(379) + DS(277) + DS(672) + DS(4453) + DS(1800) + DS(3720) + DS(908) + \
                  DS(4217) + DS(2656) + DS(3163) + 2 * (EXC + 2))
static float pl_buf[DL_TOTAL] EN_POOL;
typedef struct {
    float *b;
    int n, i;
} dl_t;
static dl_t dl[L_N];
static float pl_bw, pl_damp_l, pl_damp_r, pl_decay = 0.5f, pl_decay_t = 0.5f, pl_dd2 = 0.5f, lfo_s, lfo_c = 1.0f;
static float pl_acc, pl_ol, pl_or;               /* (the plate at half the rate: the last input, its last output) */
static uint32_t pl_ph;

static inline float tap(const dl_t *d, int k)
{
    int j = d->i - k;
    return d->b[j < 0 ? j + d->n : j];
}
static inline void push(dl_t *d, float x)
{
    d->b[d->i] = x;
    if (++d->i >= d->n)
        d->i = 0;
}
static inline float allpass(dl_t *d, int len, float x, float g)
{
    float z = tap(d, len), v = x - g * z;
    push(d, fm_flush(v));
    return z + g * v;
}
static inline float allpass_mod(dl_t *d, float len, float x, float g)
{
    int k = (int)len;
    float f = len - (float)k, z = tap(d, k) + (tap(d, k + 1) - tap(d, k)) * f, v = x - g * z;
    push(d, fm_flush(v));
    return z + g * v;
}

static inline void reverb(float in, float *ol, float *or_)
{
    float x, a, b, fb_l = tap(&dl[L_D2R], DS(3163)), fb_r = tap(&dl[L_D2L], DS(3720));
    push(&dl[L_PRE], in);
    x = tap(&dl[L_PRE], PRE_N);
    pl_bw += 0.84f * (x - pl_bw);                /* (0.6 at the full rate) */
    x = allpass(&dl[L_IN1], DS(142), pl_bw, 0.75f);
    x = allpass(&dl[L_IN2], DS(107), x, 0.75f);
    x = allpass(&dl[L_IN3], DS(379), x, 0.625f);
    x = allpass(&dl[L_IN4], DS(277), x, 0.625f);
    {
        float s = lfo_s + 0.0002f * lfo_c, c = lfo_c - 0.0002f * s;   /* (the same speed at half the rate) */
        lfo_s = s;
        lfo_c = c;
    }
    a = allpass_mod(&dl[L_APL], (float)DS(672) + (float)EXC * lfo_s, x + pl_decay * fb_l, -0.7f);
    push(&dl[L_D1L], a);
    b = tap(&dl[L_D1L], DS(4453));
    pl_damp_l += 0.64f * (b - pl_damp_l);        /* (0.4 at the full rate) */
    b = allpass(&dl[L_AP2L], DS(1800), pl_damp_l * pl_decay, pl_dd2);
    push(&dl[L_D2L], b);
    a = allpass_mod(&dl[L_APR], (float)DS(908) + (float)EXC * lfo_c, x + pl_decay * fb_r, -0.7f);
    push(&dl[L_D1R], a);
    b = tap(&dl[L_D1R], DS(4217));
    pl_damp_r += 0.64f * (b - pl_damp_r);
    b = allpass(&dl[L_AP2R], DS(2656), pl_damp_r * pl_decay, pl_dd2);
    push(&dl[L_D2R], b);
    *ol = 0.6f * (tap(&dl[L_D1R], DS(266)) + tap(&dl[L_D1R], DS(2974)) - tap(&dl[L_AP2R], DS(1913)) +
                  tap(&dl[L_D2R], DS(1996)) - tap(&dl[L_D1L], DS(1990)) - tap(&dl[L_AP2L], DS(187)) -
                  tap(&dl[L_D2L], DS(1066)));
    *or_ = 0.6f * (tap(&dl[L_D1L], DS(353)) + tap(&dl[L_D1L], DS(3627)) - tap(&dl[L_AP2L], DS(1228)) +
                   tap(&dl[L_D2L], DS(2673)) - tap(&dl[L_D1R], DS(2111)) - tap(&dl[L_AP2R], DS(335)) -
                   tap(&dl[L_D2R], DS(121)));
}

static void plate_init(void)
{
    float *p = pl_buf;
    int k, i;
    for (k = 0; k < L_N; k++) {
        dl[k].b = p;
        dl[k].n = DL_LEN[k];
        dl[k].i = 0;
        p += DL_LEN[k];
    }
    for (i = 0; i < DL_TOTAL; i++)
        pl_buf[i] = 0.0f;
    pl_bw = pl_damp_l = pl_damp_r = 0.0f;
    lfo_s = 0.0f;
    lfo_c = 1.0f;
}

/* ----------------------------------------------------------- filtri --- */
typedef struct { float z1, z2; } bq_t;
static inline float bq(const float *c, bq_t *s, float x)
{
    float y = c[0] * x + s->z1;
    s->z1 = fm_flush(c[1] * x - c[3] * y + s->z2);
    s->z2 = fm_flush(c[2] * x - c[4] * y);
    return y;
}
static bq_t f_pick[C_PICK_N], f_low[C_LOW_N], f_hp[C_HP_N], f_send[C_SEND_N];
#define FILTRO(n, c, s, x) do { int k_; for (k_ = 0; k_ < n; k_++) x = bq(c[k_], &s[k_], x); } while (0)

/* ------------------------------------------------------------ stato --- */
/* scritti dal ciclo principale, letti dall'audio */
static volatile int w_play, w_note = -1, w_prev = -1, w_bpm = 132, w_chorus = 50, w_reverb = 50,
                    w_ritmo, w_linea, w_panic,
                    w_gkeys, w_gshift, w_gpre;
static int running, ritmo, linea, step, bar;
static float to_step;               /* campioni al prossimo sedicesimo */
static float lfo, mix_ch = 0.9f, wet_g = S_WET;
#define CH_N 512
static float ch_buf[CH_N], chg_buf[CH_N];      /* basso, chitarra */
static float lfo_g, mix_g = 0.8f;
static int ch_w;

typedef struct { const int16_t *d; int n, i; float pos, r, v; } nota_t;
static nota_t basso;
typedef struct { const int16_t *d; int n, i; float v; } colpo_t;
static colpo_t clic, cassa, rullo, piatto;

static inline void colpo(colpo_t *c, const int16_t *d, int n, float v) { c->d = d, c->n = n, c->i = 0, c->v = v; }
static inline float suona(colpo_t *c) { return c->i < c->n ? (float)c->d[c->i++] * (c->v / 32767.0f) : 0.0f; }

/* ------------------------------------------------------------ ritmi --- */
typedef struct { uint16_t cassa, cassa2, rullo, piatto, forte; const char *nome; } ritmo_t;
static const ritmo_t RITMI[EN_NRITMI] = {   /* bit = sedicesimo; cassa2: battute pari */
    {0x0101, 0x0501, 0x1010, 0x5555, 0x1111, "STRAIGHT"},        /* quella approvata */
    {0x1111, 0x1111, 0x1010, 0x4444, 0x4444, "FOUR FLOOR"},
    {0x0541, 0x0541, 0x1010, 0x5555, 0x1111, "DRIVING"},
    {0x0501, 0x0501, 0x1010, 0xFFFF, 0x1111, "SIXTEENTHS"},
    {0x0401, 0x0481, 0x0100, 0x5555, 0x1111, "HALF TIME"},
    {0x0101, 0x0101, 0xD010, 0x0000, 0x0000, "MARCH"},
    {0x0505, 0x0505, 0x1010, 0x5555, 0x5555, "MOTORIK"},
    {0x0481, 0x0489, 0x1010, 0x5555, 0x1111, "BROKEN"},
    {0x0001, 0x0001, 0x0100, 0x1111, 0x1111, "SPARSE"},
    {0x1111, 0x1111, 0x0000, 0x5555, 0x4444, "NO SNARE"},
    {0x1111, 0x1111, 0x1010, 0xDDDD, 0x1111, "GALLOP HAT"},
    {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, "OFF"},
};

static float hz(int n) { return 440.0f * fm_exp2f((float)(n - 69) * (1.0f / 12.0f)); }

/* radice: la nota tenuta, che sceglie il campione (come nella prova, anche per i salti) */
static void attacca(int radice, int midi, float durata, float v, float vclic)   /* durata in campioni */
{
    int g = radice >= 43, fine;
    basso.d = g ? S_BG : S_BF;
    basso.r = hz(midi) / (g ? 100.0f : 88.65f);
    fine = (int)((float)((g ? S_BG_N : S_BF_N) - 1) / basso.r) + 1;
    basso.n = (int)durata < fine ? (int)durata : fine;
    basso.i = 0, basso.pos = 0.0f, basso.v = v;
    colpo(&clic, S_CLIC, S_CLIC_N, vclic);
}

static inline float suona_basso(void)
{
    int k, i = basso.i;
    float f, x, e = 1.0f;
    if (i >= basso.n)
        return 0.0f;
    k = (int)basso.pos, f = basso.pos - (float)k;
    x = ((float)basso.d[k] + (float)(basso.d[k + 1] - basso.d[k]) * f) * (1.0f / 32768.0f);
    basso.pos += basso.r, basso.i++;
    if (i < FADE) {
        float s = fm_sin_pi((float)i * (1.57079637f / (float)(FADE - 1)));
        e = s * s;
    }
    if (basso.n - 1 - i < FADE) {
        int m = basso.n < FADE ? basso.n : FADE;
        e *= (float)(basso.n - 1 - i) / (float)(m > 1 ? m - 1 : 1);
    }
    return x * e * basso.v;
}

/* --------------------------------------------------------- chitarra --- */
/* Sei voci sui campioni della prova (Sol3, La3; La4 per le note alte), col suo chorus.
 * Un preset suona i tasti come sono (con le armonie) oppure li arpeggia a tempo. */
#define G_VOCI 6
#define G_BASE 41                   /* nota del primo tasto (Fa4): Fa2, un ottava sotto la prova */
#define G_RIL 2646                  /* 120 ms: il tasto lasciato */
enum { G_NOTE, G_ARP, G_STRUM };
typedef struct {
    const char *nome;
    int tipo, passo;                /* passo: sedicesimi tra una nota e l'altra */
    int n;                          /* quante voci di seq */
    int8_t seq[8];                  /* G_NOTE: intervalli; G_ARP: posizioni tra le note tenute */
    uint16_t colpi;                 /* G_STRUM: bit = sedicesimo */
    int sfas;                       /* campioni tra una corda e l'altra */
} chit_t;
static const chit_t CHITARRE[EN_NCHITARRE] = {
    {"CLEAN",      G_NOTE,  0, 1, {0},                      0,      0},
    {"OCTAVES",    G_NOTE,  0, 2, {0, 12},                  0,      0},
    {"FIFTHS",     G_NOTE,  0, 3, {0, 7, 12},               0,      265},
    {"SUS NINTH",  G_NOTE,  0, 3, {0, 7, 14},               0,      660},
    {"WAVE",       G_ARP,   2, 8, {0, 1, 2, 3, 2, 1, 2, 1}, 0,      0},   /* quello della prova */
    {"RISING",     G_ARP,   2, 4, {0, 1, 2, 3},             0,      0},
    {"PEDAL",      G_ARP,   2, 8, {0, 1, 0, 2, 0, 3, 0, 2}, 0,      0},
    {"SHIMMER",    G_ARP,   2, 6, {0, 1, 2, 3, 2, 1},       0,      0},
    {"DOTTED",     G_ARP,   3, 4, {0, 2, 1, 3},             0,      0},
    {"STRUM",      G_STRUM, 1, 0, {0},                      0x4949, 330},
};

typedef struct {
    const int16_t *d;
    int len, attesa, dur, i, ril, tasto;        /* tasto: -1 = nota di un arpeggio */
    float pos, r, v, ultimo;
    uint32_t eta;
} voce_t;
static voce_t voci[G_VOCI];
static uint32_t g_eta, g_prima;
static int g_giro, g_via, g_cont;              /* arpeggio: nota nel giro, partito, sedicesimi */
static uint32_t g_rnd = 12345u;
static float g_salto, g_tempo;
static float uman(void)                         /* -1..1, a caso: nessuna nota e' uguale all'altra */
{
    g_rnd = g_rnd * 1664525u + 1013904223u;
    return (float)(int32_t)(g_rnd >> 8) * (1.0f / 8388608.0f) - 1.0f;
}
                 /* residuo di una voce rubata; orologio a strumento fermo */

static void corda(int midi, int tasto, int attesa, int dur, float v)
{
    voce_t *x = &voci[0];
    int k;
    for (k = 0; k < G_VOCI; k++) {
        if (!voci[k].d) {
            x = &voci[k];
            break;
        }
        if (voci[k].eta < x->eta)
            x = &voci[k];
    }
    if (x->d)
        g_salto += x->ultimo;
    if (midi < 69)
        x->d = S_A3, x->len = S_A3_N, x->r = hz(midi) / 219.6f;
    else
        x->d = S_A4, x->len = S_A4_N, x->r = hz(midi) / 439.6f;
    x->dur = (int)((float)(x->len - 1) / x->r);
    if (dur > 0 && dur < x->dur)
        x->dur = dur;
    x->attesa = attesa, x->i = 0, x->ril = -1, x->tasto = tasto;
    x->pos = 0.0f, x->v = v, x->ultimo = 0.0f, x->eta = ++g_eta;
}

static float suona_chitarra(void)
{
    float s = g_salto;
    int j;
    g_salto = fm_flush(g_salto * 0.97f);
    for (j = 0; j < G_VOCI; j++) {
        voce_t *x = &voci[j];
        float f, y, e = 1.0f;
        int k, resta;
        if (!x->d)
            continue;
        if (x->attesa > 0) {
            x->attesa--;
            continue;
        }
        resta = x->dur - 1 - x->i;
        k = (int)x->pos, f = x->pos - (float)k;
        if (resta < 0 || k >= x->len - 1 || x->ril == 0) {
            x->d = 0;
            continue;
        }
        y = ((float)x->d[k] + (float)(x->d[k + 1] - x->d[k]) * f) * (1.0f / 32768.0f);
        x->pos += x->r, x->i++;
        if (resta < FADE)
            e = (float)resta * (1.0f / (float)FADE);
        if (x->ril > 0)
            e *= (float)x->ril-- * (1.0f / (float)G_RIL);
        x->ultimo = y * e * x->v;
        s += x->ultimo;
    }
    return s;
}

/* le note tenute in ordine; per gli arpeggi, con meno di quattro si completa il giro */
static int accordo(uint32_t tasti, int shift, int *m)
{
    int k, n = 0, i;
    for (k = 0; k < EN_NTASTI_CH && n < G_VOCI; k++)
        if (tasti >> k & 1u)
            m[n++] = G_BASE + k + shift;            /* il tasto Fa4 suona Fa2: un ottava sotto la prova */
    if (n == 1)
        m[1] = m[0] + 7, m[2] = m[0] + 12, m[3] = m[0] + 7, n = 4;
    else if (n > 1 && n < 4) {
        for (i = n; i < 4; i++)
            m[i] = m[i - n] + 12;
        n = 4;
    }
    return n;
}

static void chitarra_passo(float lungo, int passo)
{
    const chit_t *c = &CHITARRE[w_gpre];
    uint32_t tasti = (uint32_t)w_gkeys;
    int m[G_VOCI], n, k;
    if (!tasti || c->tipo == G_NOTE)
        return;
    if (!g_via) {                               /* parte in battere */
        if (running && c->tipo == G_ARP && (passo & 1))
            return;
        g_via = 1, g_giro = 0, g_cont = 0;
    }
    n = accordo(tasti, w_gshift, m);
    if (c->tipo == G_STRUM) {
        if (c->colpi >> (running ? passo : g_cont & 15) & 1u) {
            int h = 0;
            for (k = 0; k < EN_NTASTI_CH && h < G_VOCI; k++)
                if (tasti >> k & 1u) {
                    corda(G_BASE + k + w_gshift, -1, h * c->sfas, (int)(lungo * 3.0f), 0.3f * (1.0f + 0.1f * (float)h));
                    h++;
                }
        }
    } else if (g_cont % c->passo == 0) {
        corda(m[c->seq[g_giro] % n], -1, (int)(uman() * 0.04f * lungo + 0.04f * lungo),
              (int)(lungo * (float)c->passo * 2.5f), 0.4f * (1.0f + 0.15f * uman()) * (g_giro == 0 ? 1.2f : 1.0f));
        g_giro = (g_giro + 1) % c->n;
    }
    g_cont++;
}

/* tasti premuti e lasciati, e l'orologio degli arpeggi quando il ritmo e' fermo */
static void chitarra_tasti(void)
{
    uint32_t tasti = (uint32_t)w_gkeys, nuovi = tasti & ~g_prima;
    const chit_t *c = &CHITARRE[w_gpre];
    int k, j, h;
    for (j = 0; j < G_VOCI; j++)
        if (voci[j].d && voci[j].tasto >= 0 && voci[j].ril < 0 && !(tasti >> voci[j].tasto & 1u))
            voci[j].ril = G_RIL;
    if (c->tipo == G_NOTE) {
        int ord = 0;                            /* tasti premuti insieme: una corda dopo l'altra, come una pennata */
        for (k = 0; k < EN_NTASTI_CH; k++)
            if (nuovi >> k & 1u) {
                for (h = 0; h < c->n; h++)
                    corda(G_BASE + k + w_gshift + c->seq[h], k, h * c->sfas + ord * 600, 0, (c->n > 1 ? 0.3f : 0.4f) * (1.0f + 0.12f * uman()));
                ord++;
            }
    }
    if (!tasti)
        g_via = 0;
    else if (!g_prima)
        g_tempo = 0.025f * (float)SR;           /* il tempo di premere tutto l'accordo */
    g_prima = tasti;
    if (!running && tasti && c->tipo != G_NOTE && (g_tempo -= 1.0f) <= 0.0f) {
        float lungo = (float)SR * 15.0f / (float)w_bpm;
        g_tempo += lungo;
        chitarra_passo(lungo, 0);
    }
}

static void sedicesimo(float lungo)
{
    const ritmo_t *r;
    uint16_t bit;
    if (step == 0)                              /* i cambi, a inizio battuta */
        ritmo = w_ritmo, linea = w_linea;
    r = &RITMI[ritmo];
    bit = (uint16_t)(1u << step);
    if (r->piatto & bit)
        r->forte & bit ? colpo(&piatto, S_HAT0, S_HAT0_N, 1.0f) : colpo(&piatto, S_HAT1, S_HAT1_N, 1.0f);
    if (((bar & 1) ? r->cassa2 : r->cassa) & bit)
        colpo(&cassa, S_KICK, S_KICK_N, 1.0f);
    if (r->rullo & bit)
        colpo(&rullo, S_SNARE, S_SNARE_N, 1.0f);
    chitarra_passo(lungo, step);
    {
        const int8_t *p = S_LINEE[linea][bar & 1][step];
        int n = w_note;
        if (n >= 0 && p[0] >= 0)
            attacca(n, n + p[0], lungo * (float)p[1] * 0.92f, (step & 3) ? 0.78f : 1.0f, (step & 3) ? 0.22f : 0.3f);
    }
    if (++step == 16)
        step = 0, bar++;
}

/* ------------------------------------------------------------ audio --- */
static void campione(float *ol, float *or_)
{
    float x, pk, low, a, c[2], g[2], gx, s, wl, wr, drm;
    int j;
    if (running) {
        to_step -= 1.0f;
        if (to_step <= 0.0f) {
            float lungo = (float)SR * 15.0f / (float)w_bpm;
            to_step += lungo;
            sedicesimo(lungo);
        }
    }
    chitarra_tasti();
    x = suona_basso();
    pk = x;
    FILTRO(C_PICK_N, C_PICK, f_pick, pk);
    x = fm_tanhf((x + pk * 0.7f + suona(&clic) * 0.35f) * 1.25f) * 0.8f;
    low = x;
    FILTRO(C_LOW_N, C_LOW, f_low, low);
    a = x - low;
    mix_ch += (0.018f * (float)w_chorus - mix_ch) * 0.002f;
    lfo += 0.7f / (float)SR;
    if (lfo >= 1.0f)
        lfo -= 1.0f;
    ch_buf[ch_w] = a;
    for (j = 0; j < 2; j++) {
        float d = (7.0f + 2.5f * fm_sin_turns(lfo + (j ? 0.25f : 0.0f))) * (SR / 1000.0f);
        float p = (float)ch_w - d, f;
        int k;
        if (p < 0.0f)
            p += CH_N;
        k = (int)p, f = p - (float)k;
        c[j] = (a + mix_ch * (ch_buf[k] + (ch_buf[(k + 1) & (CH_N - 1)] - ch_buf[k]) * f)) / (1.0f + mix_ch * 0.5f) + low;
    }
    gx = suona_chitarra();
    mix_g += (0.016f * (float)w_chorus - mix_g) * 0.002f;
    lfo_g += 0.45f / (float)SR;
    if (lfo_g >= 1.0f)
        lfo_g -= 1.0f;
    chg_buf[ch_w] = gx;
    for (j = 0; j < 2; j++) {
        float d = (12.0f + 3.5f * fm_sin_turns(lfo_g + (j ? 0.25f : 0.0f))) * (SR / 1000.0f);
        float p = (float)ch_w - d, f;
        int k;
        if (p < 0.0f)
            p += CH_N;
        k = (int)p, f = p - (float)k;
        g[j] = (gx + mix_g * (chg_buf[k] + (chg_buf[(k + 1) & (CH_N - 1)] - chg_buf[k]) * f)) / (1.0f + mix_g * 0.5f);
    }
    ch_w = (ch_w + 1) & (CH_N - 1);
    s = 0.5f * (c[0] + c[1]);
    FILTRO(C_HP_N, C_HP, f_hp, s);
    s = s * 0.45f + 0.5f * (g[0] + g[1]);
    FILTRO(C_SEND_N, C_SEND, f_send, s);
    reverb(s, &wl, &wr);
    wet_g += (S_WET * (float)w_reverb * 0.02f - wet_g) * 0.002f;
    drm = (suona(&cassa) + suona(&rullo) + suona(&piatto)) * 2.2f;
    *ol = fm_tanhf(((c[0] + g[0]) * 0.55f + drm + wl * wet_g) * 1.1f) * S_NORM;
    *or_ = fm_tanhf(((c[1] + g[1]) * 0.55f + drm + wr * wet_g) * 1.1f) * S_NORM;
}

/* 22,05 -> 44,1 kHz: un campione e' quello vero, l'altro un filtro a mezza banda */
static float hb[2][8];
void en_render(int32_t *out, uint32_t n, uint32_t gain_q12)
{
    static float g;
    const float gt = (float)gain_q12 * (8300000.0f / 4096.0f);
    uint32_t j;
    int ch, k;
    if (w_panic)
    {
        int k_;
        w_panic = 0, basso.n = 0, clic.n = cassa.n = rullo.n = piatto.n = 0;
        for (k_ = 0; k_ < G_VOCI; k_++)
            voci[k_].d = 0;
    }
    if (w_play != running) {
        running = w_play;
        if (running)
            step = 0, bar = 0, to_step = 1.0f, g_via = 0;
    }
    if (w_prev >= 0) {
        if (!running)
            attacca(w_prev, w_prev, 2.0f * SR, 1.0f, 0.3f);
        w_prev = -1;
    }
    for (j = 0; j + 1u < n; j += 2u) {
        float in[2], l, r;
        campione(&in[0], &in[1]);
        g += (gt - g) * 0.05f;
        for (ch = 0; ch < 2; ch++) {
            float *h = hb[ch], mid;
            for (k = 0; k < 7; k++)
                h[k] = h[k + 1];
            h[7] = in[ch];
            mid = 0.6016f * (h[3] + h[4]) - 0.1329f * (h[2] + h[5]) + 0.0385f * (h[1] + h[6]) -
                  0.0072f * (h[0] + h[7]);
            l = fm_clampf(h[3], -1.0f, 1.0f), r = fm_clampf(mid, -1.0f, 1.0f);
            out[2u * j + ch] = (int32_t)(l * g);
            out[2u * j + 2u + ch] = (int32_t)(r * g);
        }
    }
}

/* ------------------------------------------------------------ comandi --- */
void en_init(void)
{
    plate_init();
    pl_decay = S_DECAY;
    pl_dd2 = S_DECAY + 0.15f > 0.5f ? 0.5f : S_DECAY + 0.15f;
}
void en_play(int on) { w_play = on != 0; }
int en_playing(void) { return w_play; }
void en_panic(void) { w_note = -1, w_gkeys = 0, w_panic = 1; }
void en_note(int midi) { w_note = midi; }
void en_preview(int midi) { w_prev = midi; }
void en_set_bpm(int v) { w_bpm = v < EN_BPM_MIN ? EN_BPM_MIN : v > EN_BPM_MAX ? EN_BPM_MAX : v; }
void en_set_chorus(int v) { w_chorus = v; }
void en_set_reverb(int v) { w_reverb = v; }
void en_set_ritmo(int i) { w_ritmo = i; }
void en_set_linea(int i) { w_linea = i; }
void en_guitar(uint32_t keys, int shift) { w_gshift = shift, w_gkeys = (int)keys; }
void en_set_chitarra(int i) { w_gpre = i; }
const char *en_nome_chitarra(int i) { return CHITARRE[i].nome; }
const char *en_nome_linea(int i) { return S_NOMI[i]; }
const char *en_nome_ritmo(int i) { return RITMI[i].nome; }
int en_beat(void) { return ((step + 15) & 15) >> 2; }
