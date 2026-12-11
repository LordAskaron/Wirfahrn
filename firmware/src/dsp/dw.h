/* SPDX-License-Identifier: GPL-3.0-only */
/* Il motore: batteria, basso e chitarra. Suono a 22,05 kHz, uscita a 44,1 kHz. */
#pragma once
#include <stdint.h>

#define EN_NRITMI 12                 /* l'ultima e' "OFF" */
#define EN_NLINEE 16
#define EN_NCHITARRE 10
#define EN_NTASTI_CH 15              /* Fa4..Sol5 */
#define EN_BPM_MIN 80
#define EN_BPM_MAX 180

void en_init(void);
void en_render(int32_t *out, uint32_t n, uint32_t gain_q12);   /* n coppie L,R (24 bit); n pari */
void en_play(int on);
int en_playing(void);
void en_panic(void);
void en_note(int midi);              /* la nota del basso suonata ora, -1 = nessuna */
void en_preview(int midi);           /* una nota sola (a strumento fermo) */
void en_set_bpm(int bpm);
void en_set_chorus(int v);           /* 0..100, 50 = suono approvato */
void en_set_reverb(int v);           /* 0..100, 50 = suono approvato */
void en_set_ritmo(int i);            /* cambia alla prossima battuta */
void en_set_linea(int i);            /* idem */
void en_guitar(uint32_t keys, int shift);   /* bit k = tasto k della chitarra tenuto; shift in semitoni */
void en_set_chitarra(int i);
const char *en_nome_chitarra(int i);
const char *en_nome_linea(int i);
const char *en_nome_ritmo(int i);
int en_beat(void);                   /* 0..3 mentre suona */
