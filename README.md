# Darkwave / post-punk per M-VAVE FM-1 (nome da scegliere)

## Firmware 0.1 (2026-12-11): batteria e basso

`firmware/` viene da Wirfahrn (ramo `main`): hardware, USB, aggiornamento e piastra. Motore nuovo in
`firmware/src/dsp/dw.c`; campioni e filtri in `suoni.h`, generato da `tools/gen_suono.py` (non a mano).
Il pacchetto `darkwave-0.1.fwsc` lo compila GitHub Actions. **Non ancora provato sull'FM-1.**

| Comando | Cosa fa |
| --- | --- |
| Fa3-Mi4 | nota del basso (vince l'ultimo tasto) |
| PLAY / ARP | parte e si ferma / blocca il basso |
| K1 K2 K3 | tempo, chorus, riverbero (50 = suono approvato) |
| OCT- | pagina ritmo; ancora OCT-: batteria successiva |
| pagina ritmo | K1 linea, K2 batteria, OCT+ batteria sì/no, HOME esce |
| GLO | CPU e versione |
| OCT- + OCT+ 5 s | aggiornamento |

Mancano: chitarra sui tasti, looper, MIDI, salvataggio delle impostazioni. La batteria 1 è quella approvata;
le altre cinque sono proposte da ascoltare. Prove al computer: `tests/motore.py`, `tests/ui_host.c`.

## Appunti per riprendere (2026-12-10)

**Obiettivo:** firmware FM-1 con il suono post-punk/darkwave degli ultimi anni.
**Base proposta:** fork di Wirfahrn (ramo `main` di questo repo), sfoltito. Non ancora iniziato: qui ci sono solo campioni e prova audio.

**Da decidere:** tipo di strumento. A) suona da solo; B) basso e batteria su cui si suona (consigliato); C) groovebox.
Mancano anche 3-4 band o brani di riferimento.

**Giudizio sulla prima prova** (132 BPM, Fm Db Ab Eb): chitarra bellissima; chorus ottimo; basso un po' più
riverberato e con più plettro. La seconda prova (`tools/demo.py`) applica le due modifiche: da giudicare.

**Giudizio sulla seconda prova** (2026-12-11): basso meglio, ma attacco da ammorbidire; batteria da
cambiare (rullante troppo rumoroso, senza gated reverb). Richiesta: quella del kit Linn di Wirfahrn.

**Terza prova** (`tools/demo.py`), **approvata** il 2026-12-11 ("il sound c'è"): attacco del basso più morbido (meno plettro e click);
cassa, rullante con gated reverb e charleston del kit Linn, rifatti con le formule di `firmware/src/dsp/amb.c`
(ramo `main`), tutti sintetizzati.

**Batteria:** ci sono campioni propri da aggiungere in `samples/`.

**Fase due: il firmware.** Da decidere l'organizzazione: l'autore non vuole una macchina che ripeta sempre
gli stessi giri. Proposta: l'armonia la suona chi usa lo strumento (basso che segue la nota tenuta, chitarra
suonata sui tasti, riff registrabili). Primo passo tecnico: verificare che chorus e riverbero reggano in tempo reale.

## Campioni (suonati dall'autore, WAV 44,1 kHz 24 bit stereo)

| File | Note |
| --- | --- |
| bass_F2.wav | 0,47 s, crescente di circa 27 centesimi |
| bass_G2.wav | 1,0 s, crescente di circa 34 centesimi |
| bass_E2.wav | 0,95 s; suona a 79,4 Hz (Re♯2 +36 centesimi) |
| bass_A2.wav | 0,95 s; suona a 105,8 Hz (Sol♯2 +33 centesimi) |
| guitar_A4.wav | accordata, 439,6 Hz (il «la3» italiano) |
| guitar_G3.wav | accordata |
| guitar_A3.wav | accordata |
| guitar_chord_GBG.wav | accordo, non usato |

I tre nuovi (2026-12-11) non sono ancora usati in `tools/demo.py`; nel firmware va usata l'altezza misurata, non il nome.
Licenza dei campioni: da decidere.

## Dati tecnici

- Formato nel firmware: mono 22,05 kHz, SEA5, 228 byte ogni 320 campioni. I 4 campioni usati: circa 62 KB.
- Spazio app: circa 580 KB tra programma e suoni.
- Chorus: in Wirfahrn non c'è; FM-106 (github.com/PatttF/fm-106, GPL-3.0) ne ha uno in stile Juno.
- `tools/rl_dqt.c` viene da Wirfahrn (tabella SEA, MIT).
