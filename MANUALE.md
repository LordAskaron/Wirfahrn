# Wirfahrn: manualetto dei tasti

Firmware per M-VAVE FM-1 (fork di Nachtfahrt). Questo manuale elenca che cosa fa ogni tasto, pressione per pressione.
Non è stato ascoltato né provato sull'FM-1 da chi l'ha scritto: ciò che segue è ciò che il codice fa.

## I quattro strati e la tastiera

- Strati: **Drone** (gli accordi), **Seq** (Sequence), **Seq 2** (Sequence 2), **Lead**, più l'**Atmosphere** (rumore).
- La tastiera è cromatica (il primo tasto è F). Suona il Lead, a 6 note in "single".
- Ogni strato ha il suo livello (SELECT sulle sue pagine) e il suo mute (PERFORM, o la pagina Linee).
- Un mute tolto non fa effetto subito: lo strato rientra **sull'inizio della battuta successiva**, le sequenze dal primo passo.
  Un mute messo ferma lo strato subito.
- I brani partono con Seq e Seq 2 ferme: si fanno partire da GLO (pagina Linee) o da PERFORM.

## Le manopole grandi

| Manopola | Che cosa fa |
|---|---|
| PRESETS | Sceglie il brano (menù: fermo 1,5 s sceglie) |
| ALGORITHM | HOME: il modo (scala) del brano, lo stesso della pagina Key. Sulle pagine di uno strato: la voce. Sulla pagina Chords: il carattere della camminata |
| SELECT | Menù dei 12 Lead, su HOME e su tutte le pagine senza funzione propria (i livelli sono in GLO). Pagina LFO: lo strato. Pagina Pattern: gli 8 pattern con nome. Sul kit: il kit |
| MASTER | Volume |
| K1 K2 K3 K4 | I quattro valori della pagina (nomi sullo schermo) |

Su ogni pagina, la riga sopra le manopole dice in breve a che cosa serve (mentre giri una manopola, spiega la manopola).

## I tasti, uno per uno

**HOME** — pagina principale: K1 Filter, K2 Evolve, K3 Tempo, K4 Drift. Il Filter (K1) mostra per 3 secondi la curva
che chiude (Shut) o apre (Open) il suono. OCT+ tenuto 2 s: generazione automatica on/off.

**FX** — Space: Echo, Echo time, Feedback, Redux (Blur, Tone, Width, Size restano ai valori del brano). Redux, sul master come quello di Ableton: a destra scendono insieme rate (44 kHz fino a ~2 kHz) e bit (16 fino a 4); 0 = spento; non si salva. Ancora: **Atmos**:
K1 Rain, K2 Wind, K3 Space (riverbera tutta la traccia, come nello spazio), K4 Tape (rovina tutta la traccia: lo-fi, saturazione, dropout): il volume, 0-100; suona un rumore alla volta. Pioggia e vento si vedono sulla strada (alberi e nuvole).

**ENV** — Drone: Pedal, Reso, Phaser, Attack. Ancora: suono del Drone (Colour, Release, Reverb, Echo)..

**ARP** — Sequence: Density, Octave, Length, Grid. Ancora: suono (Cutoff, Decay, Reverb, Echo); Repeats (Repeat A, A time,
Repeat B, B time).

**LFO** — Prima pagina, **LFO**: SELECT sceglie lo strato (Drone, Seq, Lead, Seq 2, Atmos). K1 Shape (Sine, Triangle,
Ramp up, Ramp down, Square, Random), K2 Rate (un ciclo sul tempo: 4 bars, 2 bars, 1 bar, 2/4, 3/8, 1/4, 1/8, 1/12, 1/16, 1/32, scelti da un menù come nei drum; a destra più veloce; riparte dal primo battere), K3 Depth (0 = spento), K4 Polarity
(Bipolar, Up, Down). Muove la luminosità dello strato, in aggiunta al suo Move. Non si salva. In alto, l'onda scorre sotto un cursore fisso. Premuto ancora: **Move** (SELECT lo strato; Width, Time, Rate, Intro), poi il Lead
(Phrases, Octave, Glide, Vibrato), poi il suo suono, poi di nuovo l'LFO.

**EDIT** — Pagina Chords (otto slot): K1 slot, i tasti la radice, K2 tipo, K3 voicing, K4 Endless o Loop.
ALGORITHM cambia la camminata.

**SEQ** — Sequence 2: Zahlen, Octave, Length, Level. Ancora: suono; **Pattern** (K1 la corsia, K2 Accent, K3 Zahlen, K4
Auto o Pattern; SELECT gli 8 pattern con nome: Motorway, Nummern, Klang, Robotnik, Cosmolab, Europa, Radio, Metropolitan;
i tasti bianchi sono i passi). **Zahlen (K3) vale per Seq e Seq 2 insieme.**

**SAVE** — Atmosphere (Density, Width, Drift, Air). Ancora: suono.

**GLO** — **Linee**: quattro manopole K1 Drone, K2 Seq, K3 Seq 2, K4 Lead: il volume, 0-100. Uno strato fermo segna 0; alzandolo entra sulla battuta. Ancora:
Setup (Tune, MIDI out, Lights, Save). Ancora: Key (Memory, Root, Mode, Transpose). GLO tenuto: salva (salva anche da solo
dopo qualche secondo).

**PLAY** — avvia e ferma.

**REC** — Un tocco: **registra la Sequence**. Poi suoni le note: ogni nota è un passo (16 al massimo; un tocco di REC
chiude prima). Fino a 8 note: sequenza di 8 passi; di più: 16. Il tasto lampeggia mentre registra. **Doppio tocco**: Dub Hold
(l'eco ripete ciò che tiene, l'accordo resta). **Tenuto**: la griglia dei 16 effetti sui tasti bianchi da F3 in su.

**ARP** — la prima pagina è l'arpeggiatore del Lead: Mode (Off, Up, Down, Up-Down, Random), Rate (1/4-1/32), Octaves
(1-3), Gate. Con Mode acceso i tasti tenuti suonano a turno. Non si salva con il brano. ARP di nuovo: le pagine di Seq.

**SEL** — PERFORM: i tasti suonano il Lead; le manopole sono Ph.Drone (il phaser del Drone), Wet, Rise, Sweep. Con SEL
tenuto: i bianchi 7-11 sono le mosse, il bianco 6 il mix, il tasto più alto fa dimenticare il Lead. SEL tenuto: Lock.

**OCT- / OCT+** — Sulle pagine Sequence, Lead, Seq 2: l'ottava, un passo a pressione. Altrove, la drum machine: OCT+
accende/spegne, OCT- passa al pattern successivo (13, dal meno al più aggressivo: Boom Bap, House, Cassa, New Wave, Dekadenz, Dritto,
Motorik, Dembow, Amen, Electro, Italo, Love, Dubbin'). SELECT cambia il kit (Wirfahrn, 707, 808, 909, Linn, 303, Eleganz). K1 Kick, K2 Snare, K3 Hi-hat,
K4 Basso: girando apri il **menù** della linea (None, poi i suoi suoni; il basso: le sue linee), la manopola scorre la
lista, fermo 1,5 s si sceglie e la linea parte sul prossimo 1 o 3 (None: subito). Tenuti
entrambi 5 s: modalità di aggiornamento. **Quantizzato** (da fermi, tutto subito): pattern, kit, suoni, linea del basso, mute tolti e accensione dei drum
partono al prossimo primo o terzo quarto; il nome in attesa lampeggia e in alto compare "Drums starting".

## Quantizzato (mentre suona; da fermo tutto è subito)

- **Prossimo 1 o 3 della battuta**: le voci (Drone, Sequence, Lead, Seq 2), i cambi dei drum, shape, rate e polarity dell'LFO
  e il suo Depth da spento.
- **Inizio battuta**: i livelli lasciati rientrare (Linee e PERFORM, con "Drone starting" ecc. in bianco lampeggiante),
  Length, Grid e Octave della Sequence e di Seq 2, Root, Mode e Transpose, gli otto slot degli accordi, le note della scala
  (progressioni su HOME), il Lead che dimentica, i pattern con nome e la generazione automatica.
- **Prossimo ottavo**: la griglia effetti (REC tenuto) e il Dub Hold (REC doppio tocco), un cambio a battito, in ordine.
- Immediati: mute messi, manopole continue (Filter, Wet, Energy, Duck, livelli).
- **Cambio brano**: il brano vecchio sfuma (prima i synth, poi drum e basso) fino a un inizio battuta, almeno mezza battuta
  dopo; lì entra il nuovo e risale nello stesso ordine. Su HOME, oltre gli alberi, passa il Rheingold in senso opposto (8 s).
  Sotto ogni "starting" una barra si riempie fino al momento; in alto, quattro tacche segnano il quarto.

## Tolto in questa versione

GLO tenuto 1,5 s (ripristino della ricetta), la pagina Arc (Lead in, Bridge, Arc, Memory restano ai valori del brano),
EDIT tenuto (accordo successivo), HOME premuto due volte (la pagina Key è ora sotto GLO).

## Per sviluppare

Prova rapida: `host/build_host.sh` e `build/host/amb_host` (script di comandi). Il pacchetto è `wirfahrn.fwsc`. Il buffer
grande va nel pool (`EN_POOL`): un overflow della RAM si vede solo nella build su GitHub.
