/* SPDX-License-Identifier: GPL-3.0-only */
/* Il motore: batteria e basso. Suono a 22,05 kHz, uscita a 44,1 kHz. */
#pragma once
#include <stdint.h>

#define EN_NRITMI 6
#define EN_NLINEE 8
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
void en_set_batteria(int on);        /* idem */
const char *en_nome_linea(int i);
const char *en_nome_ritmo(int i);
int en_beat(void);                   /* 0..3 mentre suona */
