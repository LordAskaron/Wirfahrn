# WIRFAHRN

Firmware per il sintetizzatore **M-VAVE FM-1** che lo trasforma in una macchina di musica elettronica che suona da
sola e si lascia suonare: un'autostrada di notte, un drone che respira, sequenze che girano e una tastiera per
improvvisarci sopra. Il nome richiama «Wir fahr'n auf der Autobahn».

<table>
  <tr>
    <td align="center"><img src="docs/img/wirfahrn-home.png" width="240" alt="HOME: strada, auto e contachilometri"><br><b>HOME</b></td>
    <td align="center"><img src="docs/img/wirfahrn-lfo.png" width="240" alt="Pagina LFO: l'onda che muove il Drone"><br><b>LFO</b></td>
    <td align="center"><img src="docs/img/wirfahrn-ritmo.png" width="240" alt="Sezione ritmica: i pattern della batteria"><br><b>OCT-: la sezione ritmica</b></td>
  </tr>
</table>

## Cos'è

Wirfahrn guarda ai compositori elettronici degli anni '70 e '80: Kraftwerk, Jean-Michel Jarre, Brian Eno e gli altri
che facevano musica con sequenze, droni e oscillatori, lasciando che le macchine facessero il resto. Non è un
sintetizzatore da programmare nota per nota: parte da un brano (ce ne sono venti), e il brano evolve da solo. Il
musicista lo guida più che suonarlo: sceglie la scala, il tempo, quanto aprire il filtro, quali strati far sentire, e
quando vuole ci suona sopra.

Il suono è fatto di strati: un **Drone** (gli accordi), due sequenze (**Seq** e **Seq 2**), un **Lead** e
un'**Atmosfera** (pioggia, vento, spazio, nastro rovinato), più una sezione ritmica con diversi kit di batteria.

## Come si usa

1. **Accendi l'FM-1**: parte da HOME e il brano suona. Con PRESETS scegli il brano. Le manopole di HOME sono Filter,
   Evolve, Tempo e Drift; l'auto e il contachilometri seguono il tempo.
2. **ALGORITHM** in HOME cambia il modo (la scala) del brano; **SELECT** sceglie uno dei dodici Lead.
3. **La tastiera** è cromatica e suona il Lead, fino a sei note insieme. Il Lead non genera frasi da solo finché non
   glielo chiedi: **OCT+ tenuto 2 secondi** accende o spegne la generazione automatica.
4. **Gli strati**: le sequenze partono ferme. Dalla pagina **GLO** (Linee) alzi il volume di ogni strato (entra sulla
   battuta), oppure usi **PERFORM**. **PLAY** avvia e ferma, **REC** registra una sequenza suonandola.
5. **OCT-** apre la **sezione ritmica**: OCT+ accende e spegne la batteria, OCT- passa al pattern successivo, SELECT
   cambia kit (Wirfahrn, 707, 808, 909, Linn, 303, Eleganz) e le quattro manopole scelgono i suoni di cassa, rullante,
   hi-hat e basso.
6. **LFO**: fa muovere lo strato scelto con SELECT. Shape, Rate (sul tempo), Depth e Polarity; a Depth 0 è spento.
7. **FX**: Echo, Echo time, Feedback e Redux (riduce frequenza di campionamento e bit sul master). Più avanti
   l'**Atmosfera**: Rain, Wind, Space e Tape (lo-fi su tutta la traccia).
8. **GLO tenuto** salva.

Il dettaglio tasto per tasto è in [MANUALE.md](MANUALE.md).

## Cosa cambia rispetto a Nachtfahrt

- **Tastiera cromatica** con polifonia fino a sei note: i tasti neri suonano le loro note (al posto degli effetti).
- **Lead solo su richiesta**: frasi e risposte automatiche spente all'accensione.
- **Dodici lead** scelti con SELECT in HOME, con nuove voci (piano ovattato, pad jungle, string machine, ottoni,
  organo, Reese, campana e altre), e un arpeggiatore del Lead.
- **Kit sonori**: nella pagina batteria SELECT cicla tra Wirfahrn, 707, 808, 909, Linn, 303 ed Eleganz (suoni
  sintetizzati, ispirati a quelle macchine), con tredici pattern.
- **HOME ridisegnata**: strada, auto e contachilometri anni '70 che segue il tempo; pioggia e vento si vedono sulla
  strada.
- **LFO** per ogni strato, **Redux** sul master e un'Atmosfera con Space e Tape.
- **Sezione ritmica** (OCT-) che resta aperta fino a HOME.
- **Manopola Close** in PERFORM: a sinistra chiude, a destra apre.

## Compilazione e installazione

Il pacchetto da installare è `wirfahrn-1.0.0.fwsc`, che si scarica dalle [Releases](https://github.com/LordAskaron/wirfahrn/releases) del repository. Per
compilarlo da soli vedi [BUILDING.md](BUILDING.md). **Installare firmware non ufficiale è a proprio rischio.**

## Crediti

WIRFAHRN è un fork di [**Nachtfahrt**](https://github.com/FartyPants/fm1-nachtfahrt) di FartyPants: il motore, i
brani e gran parte dell'interfaccia vengono da lì. Nachtfahrt è a sua volta un fork di
[DUB-1](https://github.com/sbegueria/fm1-dub), derivato da [AMB-1](https://github.com/charlesvestal/fm1-amb) di
Charles Vestal, costruito sulla piattaforma di [Felucca](https://github.com/hugelton/Felucca) di Leo Kuroshita.
L'elenco completo di origini e licenze è in [LICENSING.md](LICENSING.md).

## Licenza

GPL-3.0-only, vedi [LICENSE](LICENSE).
