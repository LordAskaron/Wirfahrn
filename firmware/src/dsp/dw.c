/* SPDX-License-Identifier: GPL-3.0-only */
/* Batteria e basso, come tools/demo.py (suono approvato) con la piastra al posto della convoluzione.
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
                    w_ritmo, w_linea, w_batt = 1, w_panic;
static int running, ritmo, linea, batt = 1, step, bar;
static float to_step;               /* campioni al prossimo sedicesimo */
static float lfo, mix_ch = 0.9f, wet_g = S_WET;
#define CH_N 512
static float ch_buf[CH_N];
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
    {0x0101, 0x0501, 0x1010, 0x5555, 0x1111, "DRITTO"},          /* quello approvato */
    {0x1111, 0x1111, 0x1010, 0x4444, 0x4444, "IN QUATTRO"},
    {0x0541, 0x0541, 0x1010, 0x5555, 0x1111, "SPINTO"},
    {0x0501, 0x0501, 0x1010, 0xFFFF, 0x1111, "SEDICESIMI"},
    {0x0401, 0x0481, 0x0100, 0x5555, 0x1111, "MEZZO TEMPO"},
    {0x0101, 0x0101, 0xD010, 0x0000, 0x0000, "MARCIA"},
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

static void sedicesimo(float lungo)
{
    const ritmo_t *r;
    uint16_t bit;
    if (step == 0)                              /* i cambi, a inizio battuta */
        ritmo = w_ritmo, linea = w_linea, batt = w_batt;
    r = &RITMI[ritmo];
    bit = (uint16_t)(1u << step);
    if (batt) {
        if (r->piatto & bit)
            r->forte & bit ? colpo(&piatto, S_HAT0, S_HAT0_N, 1.0f) : colpo(&piatto, S_HAT1, S_HAT1_N, 1.0f);
        if (((bar & 1) ? r->cassa2 : r->cassa) & bit)
            colpo(&cassa, S_KICK, S_KICK_N, 1.0f);
        if (r->rullo & bit)
            colpo(&rullo, S_SNARE, S_SNARE_N, 1.0f);
    }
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
    float x, pk, low, a, c[2], s, wl, wr, drm;
    int j;
    if (running) {
        to_step -= 1.0f;
        if (to_step <= 0.0f) {
            float lungo = (float)SR * 15.0f / (float)w_bpm;
            to_step += lungo;
            sedicesimo(lungo);
        }
    }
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
    ch_w = (ch_w + 1) & (CH_N - 1);
    s = 0.5f * (c[0] + c[1]);
    FILTRO(C_HP_N, C_HP, f_hp, s);
    s *= 0.45f;
    FILTRO(C_SEND_N, C_SEND, f_send, s);
    reverb(s, &wl, &wr);
    wet_g += (S_WET * (float)w_reverb * 0.02f - wet_g) * 0.002f;
    drm = (suona(&cassa) + suona(&rullo) + suona(&piatto)) * 2.2f;
    *ol = fm_tanhf((c[0] * 0.55f + drm + wl * wet_g) * 1.1f) * S_NORM;
    *or_ = fm_tanhf((c[1] * 0.55f + drm + wr * wet_g) * 1.1f) * S_NORM;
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
        w_panic = 0, basso.n = 0, clic.n = cassa.n = rullo.n = piatto.n = 0;
    if (w_play != running) {
        running = w_play;
        if (running)
            step = 0, bar = 0, to_step = 1.0f;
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
void en_panic(void) { w_note = -1, w_panic = 1; }
void en_note(int midi) { w_note = midi; }
void en_preview(int midi) { w_prev = midi; }
void en_set_bpm(int v) { w_bpm = v < EN_BPM_MIN ? EN_BPM_MIN : v > EN_BPM_MAX ? EN_BPM_MAX : v; }
void en_set_chorus(int v) { w_chorus = v; }
void en_set_reverb(int v) { w_reverb = v; }
void en_set_ritmo(int i) { w_ritmo = i; }
void en_set_linea(int i) { w_linea = i; }
void en_set_batteria(int on) { w_batt = on; }
const char *en_nome_linea(int i) { return S_NOMI[i]; }
const char *en_nome_ritmo(int i) { return RITMI[i].nome; }
int en_beat(void) { return ((step + 15) & 15) >> 2; }
