# Darkwave / post-punk per M-VAVE FM-1 (nome da scegliere)

## Appunti per riprendere (2026-12-10)

**Obiettivo:** firmware FM-1 con il suono post-punk/darkwave degli ultimi anni.
**Base proposta:** fork di Wirfahrn (ramo `main` di questo repo), sfoltito. Non ancora iniziato: qui ci sono solo campioni e prova audio.

**Da decidere:** tipo di strumento. A) suona da solo; B) basso e batteria su cui si suona (consigliato); C) groovebox.
Mancano anche 3-4 band o brani di riferimento.

**Giudizio sulla prima prova** (132 BPM, Fm Db Ab Eb): chitarra bellissima; chorus ottimo; basso un po' più
riverberato e con più plettro. La seconda prova (`tools/demo.py`) applica le due modifiche: da giudicare.

**Batteria:** ora è sintetizzata; ci sono campioni propri da aggiungere in `samples/`.

## Campioni (suonati dall'autore, WAV 44,1 kHz 24 bit stereo)

| File | Note |
| --- | --- |
| bass_F2.wav | 0,47 s, crescente di circa 27 centesimi |
| bass_G2.wav | 1,0 s, crescente di circa 34 centesimi |
| guitar_G3.wav | accordata |
| guitar_A3.wav | accordata |
| guitar_chord_GBG.wav | accordo, non usato |

Servono ancora: Mi e La gravi di basso (almeno 1,5 s), Mi alto di chitarra. Licenza dei campioni: da decidere.

## Dati tecnici

- Formato nel firmware: mono 22,05 kHz, SEA5, 228 byte ogni 320 campioni. I 4 campioni usati: circa 62 KB.
- Spazio app: circa 580 KB tra programma e suoni.
- Chorus: in Wirfahrn non c'è; FM-106 (github.com/PatttF/fm-106, GPL-3.0) ne ha uno in stile Juno.
- `tools/rl_dqt.c` viene da Wirfahrn (tabella SEA, MIT).
