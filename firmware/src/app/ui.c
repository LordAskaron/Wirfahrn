/* SPDX-License-Identifier: GPL-3.0-only */
/* Schermo, tasti e manopole. Pagine: principale, menu (SEL), setup (GLO). Scritte in inglese. */
enum { PG_MAIN, PG_MENU, PG_SETUP };
enum { V_BASS, V_GUITAR, V_DRUMS, NV };
static struct {
    int page, bpm, chorus, reverb, voce, preset[NV], oct, latch, note, dirty;
    uint32_t held, keys, order[12], clock, t_say, t_draw;
    int oct_solo;
    const char *say_a, *say_b;
} ui;

#define N_BASSO 12                        /* Fa3..Mi4 */
static int nota_di(int k) { return 41 + k + 12 * ui.oct; }   /* Fa2..Mi3, in ordine */

static const char *const VOCI[NV] = {"BASS", "GUITAR", "DRUMS"};
static const int N_PRESET[NV] = {EN_NLINEE, EN_NCHITARRE, EN_NRITMI};
static const char *nome_preset(int v)
{
    int i = ui.preset[v];
    return v == V_BASS ? en_nome_linea(i) : v == V_GUITAR ? en_nome_chitarra(i) : en_nome_ritmo(i);
}

static void numero(char *b, uint32_t v)
{
    char t[12];
    int n = 0;
    do
        t[n++] = (char)('0' + v % 10u), v /= 10u;
    while (v);
    while (n)
        *b++ = t[--n];
    *b = 0;
}

static const char *nome_nota(int midi)
{
    static const char *const N[12] = {"C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B"};
    return midi < 0 ? "-" : N[midi % 12];
}

void ui_say(const char *a, const char *b)
{
    ui.say_a = a, ui.say_b = b, ui.t_say = plat_ms(), ui.dirty = 1;
}

static void riga(int y, const char *a, const char *b, uint16_t cb)
{
    cv_text(12, y + 4, &FONT_S, a, C_GRAY);
    cv_text(228 - text_w(&FONT_B, b), y, &FONT_B, b, cb);
}

static void disegna(void)
{
    char t[16];
    int y;
    for (y = 0; y < 240; y += 120) {      /* due fasce: la tela e' 240 x 144 al massimo */
        int o = -y;
        cv_begin(240, 120, C_BLACK);
        if (ui.say_a && plat_ms() - ui.t_say < 1200u) {
            cv_text((240 - text_w(&FONT_B, ui.say_a)) / 2, o + 90, &FONT_B, ui.say_a, C_WHITE);
            cv_text((240 - text_w(&FONT_B, ui.say_b)) / 2, o + 130, &FONT_B, ui.say_b, C_HI);
        } else if (ui.page == PG_SETUP) {
            cv_text(12, o + 10, &FONT_B, "SETUP", C_WHITE);
            numero(t, plat_cpu_pct()), riga(o + 60, "CPU NOW %", t, C_HI);
            numero(t, plat_cpu_peak()), riga(o + 90, "CPU PEAK %", t, C_WHITE);
            numero(t, plat_xruns()), riga(o + 120, "AUDIO DROPOUTS", t, C_HI);
            riga(o + 150, "VERSION", EN_VERSION, C_HI);
            cv_text(12, o + 210, &FONT_S, "HOME: EXIT", C_DIM);
        } else if (ui.page == PG_MENU) {
            int v;
            cv_text(12, o + 10, &FONT_B, "PRESETS", C_WHITE);
            for (v = 0; v < NV; v++) {
                int yy = o + 38 + 56 * v, sel = v == ui.voce;
                if (sel)
                    cv_rect(4, yy, 3, 44, C_HI);
                cv_text(12, yy + 4, &FONT_B, VOCI[v], sel ? C_WHITE : C_DIM);
                numero(t, (uint32_t)ui.preset[v] + 1u);
                cv_text(228 - text_w(&FONT_B, t), yy + 4, &FONT_B, t, sel ? C_HI : C_DIM);
                cv_text(12, yy + 26, &FONT_B, nome_preset(v), sel ? C_HI : C_GRAY);
            }
            cv_text(12, o + 218, &FONT_S, "SEL: NEXT        HOME: EXIT", C_DIM);
        } else {
            cv_text(12, o + 10, &FONT_B, "DARKWAVE", C_WHITE);
            if (ui.oct)
                riga(o + 10, "", ui.oct > 0 ? "OCT +1" : "OCT -1", C_AMB);
            cv_text((240 - text_w(&FONT_L, nome_nota(ui.note))) / 2, o + 48, &FONT_L, nome_nota(ui.note),
                    ui.latch ? C_WHITE : C_HI);
            numero(t, (uint32_t)ui.bpm), riga(o + 110, "K1 TEMPO", t, C_HI);
            numero(t, (uint32_t)ui.chorus), riga(o + 138, "K2 CHORUS", t, C_HI);
            numero(t, (uint32_t)ui.reverb), riga(o + 166, "K3 REVERB", t, C_HI);
            cv_text(12, o + 200, &FONT_S, en_nome_linea(ui.preset[V_BASS]), C_AMB);
            cv_text(12, o + 218, &FONT_S, ui.latch ? "ARP: BASS LATCHED" : en_playing() ? "PLAYING" : "PRESS PLAY",
                    C_DIM);
        }
        cv_blit(0, (uint32_t)y);
        lcd_sync();
    }
}

static int limita(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

static void tasti(void)
{
    uint32_t keys = plat_keys() & ((1u << N_BASSO) - 1u), down = keys & ~ui.keys;
    uint32_t k, best = 0;
    int bk = -1;
    ui.keys = keys;
    en_guitar((plat_keys() >> N_BASSO) & ((1u << EN_NTASTI_CH) - 1u), 12 * ui.oct);
    for (k = 0; k < N_BASSO; k++) {
        if (down >> k & 1u) {
            ui.order[k] = ++ui.clock;
            if (!en_playing())
                en_preview(nota_di((int)k));
        }
        if ((keys >> k & 1u) && ui.order[k] > best)   /* vince l'ultimo premuto */
            best = ui.order[k], bk = (int)k;
    }
    if (bk >= 0 && (!ui.latch || down)) {
        if (ui.note != nota_di(bk))
            ui.dirty = 1;
        ui.note = nota_di(bk);
    } else if (bk < 0 && !ui.latch && ui.note >= 0)
        ui.note = -1, ui.dirty = 1;
    en_note(ui.note);
}

static void ottava(int d)
{
    int o = limita(ui.oct + d, -1, 1);
    if (o == ui.oct)
        return;
    if (ui.latch && ui.note >= 0)
        ui.note += 12 * (o - ui.oct);
    ui.oct = o;
    ui_say("OCTAVE", o > 0 ? "+1" : o < 0 ? "-1" : "0");
}

static void cambia_preset(int d)
{
    int v = ui.voce, i = limita(ui.preset[v] + d, 0, N_PRESET[v] - 1);
    ui.preset[v] = i;
    if (v == V_BASS)
        en_set_linea(i);
    else if (v == V_GUITAR)
        en_set_chitarra(i);
    else
        en_set_ritmo(i);
    ui.dirty = 1;
}

void ui_input_only(void)
{
    uint32_t b = plat_buttons(), down = b & ~ui.held, up = ui.held & ~b;
    const uint32_t giu = 1u << B_OCTDN, su = 1u << B_OCTUP;
    int d1 = plat_enc(EN_K1), d2 = plat_enc(EN_K2), d3 = plat_enc(EN_K3), dp = plat_enc(EN_PRESET);
    ui.held = b;
    (void)plat_enc(EN_K4), (void)plat_enc(EN_SELECT), (void)plat_enc(EN_ALGO);
    if (down)
        ui.say_a = 0;
    /* OCT- / OCT+ agiscono al rilascio, e non se premuti insieme (aggiornamento) */
    if (down & (giu | su))
        ui.oct_solo = 1;
    if ((b & giu) && (b & su))
        ui.oct_solo = 0;
    if ((up & (giu | su)) && ui.oct_solo)
        ottava(up & su ? 1 : -1);
    tasti();
    if (down & (1u << B_PLAY))
        en_play(!en_playing()), ui.dirty = 1;
    if (down & (1u << B_ARP))
        ui.latch = !ui.latch, ui.dirty = 1;
    if (down & (1u << B_SEL)) {
        ui.voce = ui.page == PG_MENU ? (ui.voce + 1) % NV : V_BASS;
        ui.page = PG_MENU, ui.dirty = 1;
    }
    if (down & (1u << B_HOME))
        ui.page = PG_MAIN, ui.dirty = 1;
    if (down & (1u << B_GLO))
        ui.page = ui.page == PG_SETUP ? PG_MAIN : PG_SETUP, ui.dirty = 1;
    if (ui.page == PG_MENU && dp)
        cambia_preset(dp);
    if (ui.page != PG_SETUP) {
        if (d1)
            ui.bpm = limita(ui.bpm + d1, EN_BPM_MIN, EN_BPM_MAX), en_set_bpm(ui.bpm), ui.dirty = 1;
        if (d2)
            ui.chorus = limita(ui.chorus + 2 * d2, 0, 100), en_set_chorus(ui.chorus), ui.dirty = 1;
        if (d3)
            ui.reverb = limita(ui.reverb + 2 * d3, 0, 100), en_set_reverb(ui.reverb), ui.dirty = 1;
    }
}

static void luci(void)
{
    uint32_t b = 0, k = 0, i;
    if (en_playing())
        b |= 1u << B_PLAY;
    if (ui.latch)
        b |= 1u << B_ARP;
    for (i = 0; i < N_BASSO; i++)
        if (nota_di((int)i) == ui.note)
            k |= 1u << i;
    k |= plat_keys() & (((1u << EN_NTASTI_CH) - 1u) << N_BASSO);
    plat_glow(1);
    plat_play_red(0);
    plat_leds(b, k);
}

void ui_frame(void)
{
    uint32_t now = plat_ms();
    ui_input_only();
    luci();
    if (ui.say_a && now - ui.t_say >= 1200u)
        ui.say_a = 0, ui.dirty = 1;
    if (ui.page == PG_SETUP && now - ui.t_draw >= 500u)
        ui.dirty = 1;
    if (ui.dirty && now - ui.t_draw >= 50u) {
        ui.dirty = 0, ui.t_draw = now;
        disegna();
    }
}

void ui_init(void)
{
    static int fatto;
    if (!fatto) {
        fatto = 1;
        ui.bpm = 132, ui.chorus = ui.reverb = 50, ui.note = -1;
    }
    ui.held = plat_buttons(), ui.keys = plat_keys(), ui.say_a = 0, ui.dirty = 1;
}

void ui_splash(int f)
{
    (void)f;
    draw_text_box(0, 100, 240, &FONT_L, "DARKWAVE", C_WHITE, 1);
}
