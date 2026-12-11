/* Prova al computer della chitarra: ogni preset suona Fm Db Ab Eb (4 battute) su basso e batteria; int16 stereo 44,1 kHz su stdout. */
#define EN_HOST
#include <stdio.h>
#include <stdlib.h>
#include "../firmware/src/dsp/dw.c"
int main(void)
{
    static const int RAD[4] = {41, 37, 44, 39};
    static const int CH[4][4] = {{53, 56, 60, 65}, {53, 56, 61, 65}, {56, 60, 63, 0}, {55, 58, 63, 67}};
    int32_t o[512];
    int p, b, n, j;
    en_init(), en_set_linea(0), en_set_ritmo(0);
    for (p = 0; p < EN_NCHITARRE; p++) {
        en_set_chitarra(p);
        en_play(0);
        for (n = 0; n < 44100 / 2; n += 256) en_render(o, 256, 4096), fwrite(o, 0, 0, stdout);
        en_play(1);
        for (b = 0; b < 4; b++) {
            uint32_t keys = 0;
            long len = (long)(44100 * 4 * 60.0 / 132);
            for (j = 0; j < 4; j++) if (CH[b][j] && (p >= 4 || j == 0 || j == 2)) keys |= 1u << (CH[b][j] - 53);
            en_note(RAD[b]);
            en_guitar(keys, 0);
            for (n = 0; n < len; n += 256) {
                int k;
                if (n > len - 3000) en_guitar(0, 0);
                en_render(o, 256, 4096);
                for (k = 0; k < 512; k++) { int16_t v = (int16_t)(o[k] >> 8); fwrite(&v, 2, 1, stdout); }
            }
        }
        en_guitar(0, 0);
        for (n = 0; n < 44100; n += 256) {
            int k;
            en_render(o, 256, 4096);
            for (k = 0; k < 512; k++) { int16_t v = (int16_t)(o[k] >> 8); fwrite(&v, 2, 1, stdout); }
        }
        en_play(0);
    }
    return 0;
}
