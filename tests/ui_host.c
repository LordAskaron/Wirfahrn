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
    KEYS = 1; giro(); assert(ui.note == 41);            /* Fa = Fa2 */
    KEYS = 0; giro(); assert(ui.note == -1);
    premi(B_ARP); KEYS = 1u << 3; giro(); KEYS = 0; giro(); assert(ui.note == 44);   /* bloccato: Lab */
    foto("build/ui_1.ppm");
    premi(B_OCTDN); assert(ui.page == PG_RITMO && ui.ritmo == 0);
    premi(B_OCTDN); assert(ui.ritmo == 1);
    ENC[EN_K1] = 3; giro(); assert(ui.linea == 3);
    premi(B_OCTUP); assert(!ui.batt);
    BTN = 1u << B_OCTDN; giro(); BTN |= 1u << B_OCTUP; giro(); BTN = 0; giro();
    assert(ui.ritmo == 1 && !ui.batt);                  /* insieme: nessun cambio */
    foto("build/ui_2.ppm");
    premi(B_HOME); assert(ui.page == PG_MAIN);
    ENC[EN_K1] = 500; giro(); assert(ui.bpm == EN_BPM_MAX);
    premi(B_GLO); foto("build/ui_3.ppm");
    puts("ui: ok");
    return 0;
}
