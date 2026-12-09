# WIRFAHRN

Firmware ambient / synthwave per il sintetizzatore **M-VAVE FM-1**: un'autostrada di notte, un pad che si muove da
solo e una tastiera da suonare.

## Crediti

WIRFAHRN è un fork di [**Nachtfahrt**](https://github.com/FartyPants/fm1-nachtfahrt) di FartyPants: il motore, i
brani e gran parte dell'interfaccia vengono da lì. Nachtfahrt è a sua volta un fork di
[DUB-1](https://github.com/sbegueria/fm1-dub), derivato da [AMB-1](https://github.com/charlesvestal/fm1-amb) di
Charles Vestal, costruito sulla piattaforma di [Felucca](https://github.com/hugelton/Felucca) di Leo Kuroshita.
L'elenco completo di origini e licenze è in [LICENSING.md](LICENSING.md).

## Cosa cambia rispetto a Nachtfahrt

- **Tastiera cromatica**: i tasti neri suonano le loro note (al posto degli effetti).
- **Polifonia** fino a sei note.
- **Progressioni di accordi**: otto, scelte con ALGORITHM in HOME (mostrate come gradi); i tasti bianchi le suonano.
- **Lead solo su richiesta**: frasi e risposte automatiche spente all'accensione (in HOME, OCT+ tenuto 2 secondi le accende, con un rimescolamento di tutti i livelli, o le spegne).
- **Kit sonori**: nella pagina batteria SELECT cicla tra Wirfahrn, 707, 808, 909, Linn, 303 ed Eleganz (suoni sintetizzati, ispirati a quelle macchine).
- **Dodici lead** scelti con SELECT in HOME, con nuove voci (piano ovattato, pad jungle, string machine, ottoni,
  organo, Reese, campana e altre).
- **HOME ridisegnata**: strada, auto e contachilometri anni '70 che segue il tempo (terza manopola).
- **Accordi a schermo** mentre suoni; nella pagina EDIT ogni accordo con il suo grado (es. `Am/V`).
- **Sezione ritmica** (OCT-) che resta aperta fino a HOME; il secondo tocco cambia stile.
- **Manopola Close** in PERFORM: a sinistra chiude, a destra apre.

## Compilazione e installazione

Vedi [BUILDING.md](BUILDING.md). Il pacchetto da installare è `wirfahrn.fwsc`; la build su GitHub Actions lo
pubblica come artefatto `firmware`. Installare firmware non ufficiale è a proprio rischio.

## Licenza

GPL-3.0-only, vedi [LICENSE](LICENSE).
