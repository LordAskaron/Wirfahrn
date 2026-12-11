/* Prova al computer di schermo e tasti. Scrive le schermate in build/ui_*.ppm */
#define EN_HOST
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdint.h>
static uint16_t fb[240 * 240];
static void lcd_sync(void) {}
static void lcd_fill(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint16_t c)
{
    for (uint32_t j = 0; j < h; j++)
        for (uint32_t i = 0; i < w; i++)
            fb[(y + j) * 240 + x + i] = (uint16_t)(c >> 8 | c << 8);
}
static void lcd_blit(uint32_t x, uint32_t y, uint32_t w, uint32_t h, const uint16_t *p)
{
    for (uint32_t j = 0; j < h; j++)
        memcpy(&fb[(y + j) * 240 + x], p + j * w, w * 2);
}
#include "../firmware/src/gfx.c"
#include "../firmware/src/app/app.h"
#include "../firmware/src/dsp/dw.c"
static uint32_t T, BTN, KEYS;
static int ENC[NE];
uint32_t plat_ms(void) { return T; }
uint32_t plat_buttons(void) { return BTN; }
uint32_t plat_keys(void) { return KEYS; }
int32_t plat_enc(int r) { int v = ENC[r]; ENC[r] = 0; return v; }
void plat_leds(uint32_t b, uint32_t k) { (void)b, (void)k; }
void plat_glow(int on) { (void)on; }
void plat_play_red(int r) { (void)r; }
uint32_t plat_cpu_pct(void) { return 12; }
uint32_t plat_cpu_peak(void) { return 15; }
uint32_t plat_xruns(void) { return 0; }
#include "../firmware/src/app/ui.c"
static void giro(void) { for (int i = 0; i < 100; i++) T += 16, ui_frame(); }
static void premi(int b) { BTN = 1u << b; giro(); BTN = 0; giro(); }
static void foto(const char *nome)
{
    FILE *f = fopen(nome, "wb");
    fprintf(f, "P6 240 240 255\n");
    for (int i = 0; i < 240 * 240; i++) {
        uint16_t c = (uint16_t)(fb[i] >> 8 | fb[i] << 8);
        fputc((c >> 11) * 255 / 31, f), fputc((c >> 5 & 63) * 255 / 63, f), fputc((c & 31) * 255 / 31, f);
    }
    fclose(f);
}
int main(void)
{
    palette_set(1);
    en_init(), ui_init();
    premi(B_PLAY); assert(en_playing());
    for (int k = 0; k < 12; k++) { KEYS = 1u << k; giro(); assert(ui.note == 41 + k); }   /* Fa..Mi in ordine */
    KEYS = 0; giro(); assert(ui.note == -1);
    premi(B_OCTUP); KEYS = 1; giro(); assert(ui.note == 53); KEYS = 0; giro();
    premi(B_OCTDN); premi(B_OCTDN); premi(B_OCTDN); assert(ui.oct == -1);
    premi(B_OCTUP); assert(ui.oct == 0);
    BTN = 1u << B_OCTDN; giro(); BTN |= 1u << B_OCTUP; giro(); BTN = 0; giro();
    assert(ui.oct == 0);                                  /* insieme: nessun cambio */
    premi(B_ARP); KEYS = 1u << 3; giro(); KEYS = 0; giro(); assert(ui.note == 44);   /* bloccato: Ab */
    foto("build/ui_1.ppm");
    premi(B_SEL); assert(ui.page == PG_MENU && ui.voce == V_BASS);
    ENC[EN_PRESET] = 99; giro(); assert(ui.preset[V_BASS] == EN_NLINEE - 1);
    premi(B_SEL); assert(ui.voce == V_GUITAR);
    ENC[EN_PRESET] = 4; giro(); assert(ui.preset[V_GUITAR] == 4);
    premi(B_SEL); assert(ui.voce == V_DRUMS);
    ENC[EN_PRESET] = 99; giro(); assert(!strcmp(en_nome_ritmo(ui.preset[V_DRUMS]), "OFF"));
    foto("build/ui_2.ppm");
    premi(B_SEL); assert(ui.voce == V_BASS);
    premi(B_HOME); assert(ui.page == PG_MAIN);
    ENC[EN_PRESET] = -3; giro(); assert(ui.preset[V_BASS] == EN_NLINEE - 1);
    ENC[EN_K1] = 500; giro(); assert(ui.bpm == EN_BPM_MAX);
    premi(B_GLO); foto("build/ui_3.ppm");
    puts("ui: ok");
    return 0;
}
