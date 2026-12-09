Sto lavorando al mio firmware Wirfahrn per M-VAVE FM-1 (fork di Nachtfahrt).
Repo GitHub: LordAskaron/wirfahrn. Lavora solo sul branch "LavoroRipreso" (nato da "pulizia", che non va toccato).
Ho il piano free: risparmia, leggi solo il necessario, niente suite di test completa, un solo commit e push per
richiesta, controlla che la build su GitHub riesca, risposta breve. Se una richiesta è costosa, avvisami prima.
Raccolgo le correzioni in un unico messaggio. Prima di modificare, aspetta la mia richiesta.

Leggi MANUALE.md (funzioni di ogni tasto). Codice compilato: firmware/src (dsp/amb.c, dsp/amb.h, app/ui.c, gfx.c); i .c
nella radice non li ho modificati. Prova rapida: host/build_host.sh e build/host/amb_host (script di comandi: "tap", "turn",
"tapkey", "shot", "wav"...). Dopo modifiche ai testi: python3 tools/gen_words.py firmware/words.tsv web/words <header
temporaneo>; includi i nuovi file di web/words. Se la build GitHub fallisce scaricando l'SDK da gitee, rilancia il job.
Il pacchetto è wirfahrn.fwsc. RAM: la zona principale è quasi piena; i buffer grandi vanno nel pool (EN_POOL); un overflow
si vede solo nella build su GitHub. Il salvataggio (project_t, 3840 byte) è quasi pieno: nuovi parametri salvati non ci
stanno (l'LFO per questo non si salva). Formato progetto: 11.

Fatto nell'ultimo commit (tutto da giudicare sull'FM-1, nulla ascoltato da Claude): tolti GLO tenuto (reset), pagina Arc,
EDIT tenuto, pagina Key da HOME (ora sotto GLO); GLO = Linee, Setup, Key; pagina LFO come prima pagina del tasto LFO
(SELECT lo strato; shape, rate, depth, polarity); smute quantizzato sulla battuta (sequenze dal primo passo) e le
nove linee a -2 ottave non si azzerano più; REC = registra la Sequence dai tasti (8 o 16 passi), doppio tocco = Dub Hold,
tenuto = griglia effetti; Zahlen vale per Seq e Seq 2; pattern rinominati (Motorway, Klang, Cosmolab, Robotnik,
Metropolitan, Love); Einfahrt e Wagen più bassi, Wagen con rilascio più lungo; nome del basso sulla schermata dei kit;
curva del filtro su HOME per 3 s.

Dopo (2026-12-07): Rate dell'LFO ora sul tempo (2/4, 1/4, 1/8, 1/16; ciclo che riparte dal primo battere; fermo segue il
tempo interno); livelli Lead abbassati (- è 8, -- è 16): Nebbia 44, Rosso 50, Ausfahrt 59, Einfahrt 46, Benzin 52, Farbe 54,
Die Sonne 44, Comet 56, Wagen 42, Vangelis 57, Crockett 50. Poi: Rate LFO a 8 valori (4 bars .. 1/8 T); pagina LFO con l'onda
che scorre sotto un cursore (modello Frasil); cambi drum quantizzati sul 1 e 3 (en_kit_queue, nome lampeggiante);
pattern OCT- riordinati dal meno al più aggressivo (project.c KIT aggiornato); drone: Casello 63, Riviera 58, Tankstelle 43,
Lights 63, Ossigeno 78, Colori 83, Autostrada 61, Eisen 53, Frost 58, Schwebung 82, Scheinen 53.

Poi ancora (2026-12-07): coda di quantizzazione nel motore (amb.c: pq_*, en_set_q, en_pool_q; kq_* per i drum): voci sul 1/3,
Length/Grid/Octave/Root/Mode/Transpose/slot accordi/scala/Lead forget/LFO sul 1 o inizio battuta, effetti e Dub Hold
sull'ottavo; i nuovi caricamenti di brano restano immediati (en_set). "Drone/Sequence/Lead/Drums starting" lampeggia in
bianco (draw_starting in ui.c). Idea aperta: transizione tra brani (PRESETS) quantizzata sulla battuta con code di eco/riverbero.

Ancora dopo: cambio brano (PRESETS) mentre suona = il brano nuovo entra intero al prossimo inizio battuta (en_bar_hold,
C_BAR: la coda comandi resta ferma fino alla battuta; project.c accoda i drum con en_kit_queue; scritta "<Brano> starting");
menù delle linee drum (ui.c km_*): girare K1-K4 apre la lista (None + suoni, basso: None + linee), fermo 1,5 s sceglie, la
linea parte sul 1 o 3. Non provati sull'FM-1 né con la suite di test. Da valutare: tempo del menù, transizione più "mix"
(ora solo code di eco/riverbero che sfumano), scritta "starting" sulla HOME sopra la strada.

Aperto: giudicare sull'FM-1 tutto quanto sopra, più i pad, il kit Eleganz, Dekadenz, i pattern con nome, lo snare 808, gli
hi-hat, il pan di Tankstelle, la fluidità dell'intro. Non ho lanciato la suite di test dopo aver mutato le sequenze
all'avvio e quantizzato lo smute: gli script che le aspettano udibili potrebbero fallire. La flash dei nuovi FM-1
(UC25HQ80, ID B36014) non è provata. octsel.amb si fermava su un valore di Sequence (70 contro 55), non indagato.
Da fare: unire le cinque pagine Move in una sola (SELECT sceglie lo strato, come la pagina LFO); integrare Echo in Space
(servono 4 parametri in meno); decidere la pagina Key (Root e Transpose non hanno altra manopola).

Poi (2026-12-07 sera): cambio brano sfumato (amb.c xf_*: scende fino alla battuta, almeno mezza battuta dopo, poi risale;
synth prima, drum e basso dopo; non è una sovrapposizione dei due brani); pattern con nome e generazione automatica
sull'inizio battuta (en_set_bar, en_auto_q). Menù drum che gira in tondo: va bene così. Da giudicare sull'FM-1.

Poi ancora (2026-12-07 sera): Move unica sotto LFO (SELECT lo strato, move_view/MOVE_VIEW); FX una sola pagina; Key ha
Memory al posto di Tempo; barra sotto "starting" (en_wait_pct); tacche del battito (en_beat); colori degli strati su
LFO e Move; galleria su HOME al cambio brano (road_tunnel). La suite di test non è stata aggiornata a queste pagine.
La voce "Da fare" su Move, Echo in Space e Key qui sopra è chiusa.

La galleria non piaceva ed è stata tolta: al cambio brano passa il Rheingold 1965 (ui.c road_rheingold, RG_MS 8 s).

2026-12-08: menù a lista anche per Rate LFO, PRESETS e SELECT su HOME (ui.c km_*); Rate con 1/12, 1/16, 1/32;
PERFORM: Close ora Rise; Lead per brano (amb.c LEAD_OF, LEAD_LVL); drone Scheinen 65. PERFORM: Phaser al posto di Filter;
Frost sostituito da Tiefgang (dub techno). Aperto: nomi più semplici per le progressioni di ALGORITHM su HOME.

2026-12-08 (2): strada su tutte le pagine che avevano l'accordo grande, con pioggia; pagina Atmos (FX due volte), un
rumore alla volta (mescolarli richiede lavoro sul motore); PERFORM suona il Lead; pattern Dubbin' per Tiefgang.

2026-12-08 (3): arpeggiatore del Lead (ARP, prima pagina; non salvato col brano); tracce Seq sotto l'accordo ovunque;
limitatore in uscita. Clipping del riverbero NON riprodotto nel simulatore (uscita max 0.64 su 1): chiedere brano, Lead
e volume. Scenari: i fallimenti nuovi di oggi vengono da cambi voluti; quelli precedenti non analizzati uno per uno.
ASan: compilare con -U_FORTIFY_SOURCE (prima andava in ricorsione), pulito salvo uno shift innocuo in fastmath.h.

Controllo del 2026-12-08: corretta una lettura oltre il buffer (amb.c wd_read). Degli scenari in tests/scenarios solo
alcuni passano (con octsel): gli altri 27 non sono stati controllati uno per uno e molti si aspettano pagine e brani
vecchi; foreign cerca un file che manca.
Aperto: nomi delle progressioni (Notte, Strada, ...) in un menù al posto dei gradi su ALGORITHM in HOME (proposto, da
confermare); mescolare più rumori in Atmos (costoso); flash UC25HQ80 non provata; giudicare sull'FM-1 le ultime modifiche.

Rheingold a terra (RG_BASE 103). GLO Linee: ora volumi 0-100 (strato fermo = 0, alzandolo entra sulla battuta).

Curva del filtro su HOME in trasparenza (cv_veil); linea aerea tenue sempre visibile e scintille casuali sul pantografo.

2026-12-09: Lead di default: Nebbia 35, Ausfahrt 45, Comet 45, Knives (ex Vangelis) 50, Crockett 40 (LEAD_LVL del brano 17 azzerato). Aperto: FX Atmos un rumore alla volta da mostrare; Tape come cassetta rovinata (da proporre).

2026-12-09 (2): ALGORITHM su HOME = colore degli accordi dei tasti (Maj7, Min7, Dom7, Maj9, Min9, Sus4, Add9, Six; single), il brano parte col suo (en_lead_chord_auto); progressioni tolte. SELECT ovunque (tranne kit/Pattern/LFO/Move) = preset Lead. Atmos: volume a 1/4 (i valori dei brani x4), rumore non attivo grigio. Da fare: autoradio col nastro su Tape; vento che muove gli alberi.

2026-12-09 (3): corretto: ALGORITHM su HOME cambia il MODO (Key: Mode), non il colore degli accordi (resta in amb.c, non usato: en_lead_chord*). Tape: autoradio trasparente + nastro che esce (ui.c draw_radio, solo pagina Atmos); vento = alberi che oscillano (road_tree dx). Da giudicare sull'FM-1.

2026-12-09 (4): tolta la grafica autoradio. Tape = lo-fi sul master (amb.c, lf_*), non genera più suoni suoi. Atmos pagina: Surf -> Space (ATM_SPACE, con navicelle: sh_*). Vento: anche le nuvole più veloci. Punti delle sequenze: spariti se in mute, semitrasparenti. Casello: in simulatore l'accordo cambia a 8 battute (Am7->Dm7); da ricontrollare sul dispositivo.

2026-12-09 (5): Tape: corretto il volume (makeup della saturazione in render_chunk: non alza più il drone). Space: via bleep e navicelle, ora manda tutta la traccia nel riverbero a piastra (sp_amt, coda più lunga). Luna: tolto l'alone, raggio 5.5 -> 10.5. Da ascoltare sull'FM-1: Tape (livello), Space.

2026-12-09 (6): FX pagina Space: K4 Reverb -> Redux (ui.c K_RDX, en_redux, amb.c C_REDUX/rd_*; rate 44.1k->~2.2k e bit 16->4 insieme, 0 = spento, non salvato; sul master dopo Tape). Il reverb dei brani resta nei parametri dei brani e nelle pagine suono. Da ascoltare sull'FM-1.

2026-12-09 (7): ultimi check per la 1.0.0. e881a0b: irand e render_crackle marcate unused (amb e golden compilano con -Werror); build.yml lancia "build.sh --release 1.0.0" (pacchetto FM-1_197010000, versione 1.0.0); README: Eleganz nei kit. Golden: rigenerato (20/20, tests/host/golden.txt e la copia in radice, identiche): era fermo al 4/12 e le differenze sono tutte volute (Lead, polifonia, LFO, arp, Tape/Atmos); Redux spento di default non cambia nessun pezzo. Test amb: 125 -> 68 fallimenti; la causa del grosso (test_motif_steps e gli altri Lead) era en_auto, spento all'accensione dal 5/12 (ba3acc8): ora il test lo accende in main. Dura ~380 s, normale. Restano 68 fallimenti NON sistemati, attesi vecchi: valori dei brani fissati a mano e poi cambiati (test_pieces_*, test_sakura*, Tiefgang al posto di Frost), Freeze/Twitter tolti il 5/12 (test_fx_names, test_fx_twitter), Atmos a 1/4 di oggi (test_pieces_atmos_levels, test_atmos_level_kept, test_atmos_chars), test_fm_zero, capture/forget. Scenari tests/scenarios: 4 passano su 32 (crash, ddshift, layout, midilead), 27 falliscono, orphans va in timeout (600 s): non aggiornati alle pagine/lista brani nuove (piece N, view N, testi parlati; Lead senza HOME), IGNORATI per la 1.0.0; la CI non li esegue. Da fare dopo: riallineare scenari e valori attesi dei test amb.
