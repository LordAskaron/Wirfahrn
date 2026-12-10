# WIRFAHRN

Firmware for the **M-VAVE FM-1** synthesizer that turns it into an electronic music machine that plays itself and
lets you play along: a motorway at night, a breathing drone, circling sequences and a keyboard to improvise over them.
The name nods to "Wir fahr'n auf der Autobahn".

<table>
  <tr>
    <td align="center"><img src="docs/img/wirfahrn-home.png" width="240" alt="HOME: road, car and odometer"><br><b>HOME</b></td>
    <td align="center"><img src="docs/img/wirfahrn-lfo.png" width="240" alt="LFO page: the wave that moves the Drone"><br><b>LFO</b></td>
    <td align="center"><img src="docs/img/wirfahrn-ritmo.png" width="240" alt="Rhythm section: the drum patterns"><br><b>OCT-: the rhythm section</b></td>
  </tr>
</table>

## What it is

Wirfahrn looks to the electronic composers of the 1970s and '80s: Kraftwerk, Jean-Michel Jarre, Brian Eno and the
others who made music with sequences, drones and oscillators and let the machines do the rest. It is not a synthesizer
to program note by note: you start from a piece (there are twenty), and the piece evolves on its own. You steer it
more than you play it: choose the scale, the tempo, how far to open the filter and which layers to hear, and play
over it whenever you like.

The sound is built from layers: a **Drone** (the chords), two sequences (**Seq** and **Seq 2**), a **Lead** and an
**Atmosphere** (rain, wind, space, worn tape), plus a rhythm section with several drum kits.

## How to use it

1. **Switch the FM-1 on**: it starts at HOME and the piece plays. PRESETS chooses the piece. The HOME knobs are Filter,
   Evolve, Tempo and Drift; the car and the odometer follow the tempo.
2. **ALGORITHM** at HOME changes the mode (scale) of the piece; **SELECT** chooses one of the twelve Leads.
3. **The keyboard** is chromatic and plays the Lead, up to six notes at once. The Lead does not generate phrases on
   its own until you ask: **hold OCT+ for 2 seconds** to switch automatic generation on or off.
4. **The layers**: the sequences start stopped. Raise each layer's volume on the **GLO** (Lines) page (it comes in on
   the bar), or use **PERFORM**. **PLAY** starts and stops, **REC** records a sequence as you play it.
5. **OCT-** opens the **rhythm section**: OCT+ switches the drums on and off, OCT- goes to the next pattern, SELECT
   changes the kit (Wirfahrn, 707, 808, 909, Linn, 303, Eleganz) and the four knobs choose the kick, snare, hi-hat and
   bass sounds.
6. **LFO**: moves the layer chosen with SELECT. Shape, Rate (synced to the tempo), Depth and Polarity; at Depth 0 it
   is off.
7. **FX**: Echo, Echo time, Feedback and Redux (lowers the sample rate and bit depth of the master). Further on, the
   **Atmosphere**: Rain, Wind, Space and Tape (lo-fi over the whole track).
8. **Hold GLO** to save.

The key-by-key reference is in [MANUALE.md](MANUALE.md) (in Italian).

## What changes from Nachtfahrt

- **Chromatic keyboard** with up to six-note polyphony: the black keys play their notes (instead of the effects).
- **Lead only on request**: automatic phrases and answers are off at power-on.
- **Twelve leads** chosen with SELECT at HOME, with new voices (muffled piano, jungle pad, string machine, brass,
  organ, Reese, bell and others), and a Lead arpeggiator.
- **Drum kits**: on the drum page SELECT cycles through Wirfahrn, 707, 808, 909, Linn, 303 and Eleganz (synthesized
  sounds inspired by those machines), with thirteen patterns.
- **Redesigned HOME**: road, car and a 1970s odometer that follows the tempo; rain and wind show on the road.
- An **LFO** for every layer, **Redux** on the master and an Atmosphere with Space and Tape.
- A **rhythm section** (OCT-) that stays open until you press HOME.
- A **Close knob** in PERFORM: left closes, right opens.

## Building and installing

The package to install is `wirfahrn-1.0.1.fwsc`, downloadable from the repository's
[Releases](https://github.com/LordAskaron/Wirfahrn/releases). To build it yourself see [BUILDING.md](BUILDING.md).
**You install unofficial firmware at your own risk.**

## Credits

WIRFAHRN is a fork of [**Nachtfahrt**](https://github.com/FartyPants/fm1-nachtfahrt) by FartyPants: the engine, the
pieces and much of the interface come from there. Nachtfahrt is in turn a fork of
[DUB-1](https://github.com/sbegueria/fm1-dub), derived from [AMB-1](https://github.com/charlesvestal/fm1-amb) by
Charles Vestal, built on the [Felucca](https://github.com/hugelton/Felucca) platform by Leo Kuroshita.
The full list of origins and licenses is in [LICENSING.md](LICENSING.md).

## License

GPL-3.0-only, see [LICENSE](LICENSE).
