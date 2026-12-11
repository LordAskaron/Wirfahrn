/* Prova al computer del motore: suona le otto linee e scrive int16 stereo a 44,1 kHz su stdout. */
#define EN_HOST
#include <stdio.h>
#include <stdlib.h>
#include "../firmware/src/dsp/dw.c"
int main(int argc, char **argv)
{
    static const int RADICI[4] = {41, 37, 44, 39};
    int linea = argc > 1 ? atoi(argv[1]) : 0;
    long tot = (long)(44100 * 8 * 4 * 60.0 / 132), n;
    int32_t o[256 * 2];
    en_init();
    en_set_linea(linea);
    en_play(1);
    for (n = 0; n < tot; n += 256) {
        double barra = n / (44100 * 4 * 60.0 / 132) + 0.02;
        int j;
        en_note(RADICI[(int)barra & 3]);
        en_render(o, 256, 4096);
        for (j = 0; j < 512; j++) {
            int16_t v = (int16_t)(o[j] >> 8);
            fwrite(&v, 2, 1, stdout);
        }
    }
    return 0;
}
