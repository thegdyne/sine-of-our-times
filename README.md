# Sine of Our Times

A drone instrument with the look of old laboratory equipment, by Rumination Lab. Three tones ring a tube of air, and a grid lets
anything that moves in it move almost any control. It plays by itself. Give it a voice and the drone says the words.

![The Sine of Our Times panel](docs/images/panel.jpg)

For macOS (AU, VST3 and a standalone app) and Linux (VST3 and a standalone app). Free and open source.

Its bigger relation, with an 8 x 8 matrix that carries sound as well as movement, is
[Times of Our Sines](https://github.com/thegdyne/times-of-our-sines). It is in the making.

## Install

### macOS 11 or newer, Apple Silicon or Intel

Paste this into Terminal, then quit and reopen your DAW:

```bash
curl -fsSL https://raw.githubusercontent.com/thegdyne/sine-of-our-times/main/scripts/install-mac.sh | bash
```

It installs the AU and the VST3 for you only, with no password. Logic uses the AU; Ableton and Bitwig
can use the VST3. The plugin isn't signed by Apple. If you download the zip with a browser instead,
macOS will block it until you clear that.

### Linux (x86_64, glibc 2.38 or newer: Ubuntu 24.04, Mint 22, Fedora 40)

From the [latest release](https://github.com/thegdyne/sine-of-our-times/releases/latest):

- **Ubuntu and Mint:** install the `.deb`, which has the standalone app and the VST3:
  `sudo apt install ./sine-of-our-times_0.2.0_amd64.deb`. In the app, the microphone starts muted: Options, Audio/MIDI Settings, untick
  Mute audio input. Use headphones, or it will feed back.
- **Other systems, for Bitwig and the like:** unpack the VST3 into `~/.vst3`:
  `mkdir -p ~/.vst3 && tar -xzf sine-of-our-times-0.2.0-vst3-linux.tar.gz -C ~/.vst3`.
  The window needs WebKitGTK 4.1 (`webkit2gtk4.1` on Fedora).

### Windows

Not yet.

## Set it up

**In Logic,** make a new software instrument track. In its Instrument slot, choose **AU MIDI-controlled Effects**, **Rumination
Lab**, **Sine of Our Times**. It sounds straight away. To give it a voice, pick its track in **Side Chain** in the plugin
window's header.

**In Bitwig, Ableton and most DAWs,** put it on a track as an effect. It sounds with nothing coming in.

## Start here

1. Turn **Pitch** and **Length**. The tube rings loudest when the two agree, and the screen says how close they are.
2. Turn up **Fold** and **Strain** for more overtones. Past 70% Strain, the tube feeds itself.
3. Hit **Strike**, then change **Ring** and hit it again.
4. Press **Example** in Modulation, and slide **Coupling** to the right.
5. Give it a voice. Turn **Length** and **Ring** while it speaks.

Rest the pointer on anything to see what it does.

There is a full guide, from first sound to what every part does: [docs/GUIDE.md](docs/GUIDE.md).

## The grid

Four columns are what moves. Five rows are what gets moved. A knob where they cross says how far. It carries no sound, only
movement.

- **Patch a row:** press its name, then click the dial, fader, switch or button it should move. There are twenty.
- **Patch a column:** press its name, then click one of the displays on the screen: the tones beating, the tube's level, the
  overtones, Drift, the Memory's steps, or how loud or how bright the input is.
- **The same source in two columns** gives two versions of it, spread round the circle, so they never move alike.
- **Coupling** is how much of the grid is at work. At None, everything stays where you set it.
- **Reset** empties the grid and patches it back as it was at the start.

A dial being moved lights from where you set it to where it has got to.

## Give it a voice

The drone gives way to whatever comes in, and says it on notes of its own. The dials you play the drone with shape the voice too:

- **Pitch, Interval** and **Beat** are the chord it is said on. **Fold** is how bright.
- **Length** is the size of the throat, from small and bright to big and dark.
- **Listen** hollows it out in different places.
- **Ring** is how long each sound hangs on, from clipped to a held chord.
- **Strain** breaks it up, and **Damp** clips it.

**From input** is how loud it is. **Voice**, under the meter, is how much of that you hear against the voice as it came in: at 0 it is
left alone. Both are dim while nothing is coming in.

A voice can also work the grid: patch a column to **Input level** or **Input bright**. Patch that to **Strike**, and words ring the bell.

## The controls

- **Tones:** **Pitch**, **Interval** (the third tone, as a multiple of Pitch), **Beat** (how often the first two swell against each
  other) and **Fold** (folds the tops of the wave back down on themselves).
- **Memory:** a loop of eight steps. **Hold** fully up repeats it for ever; lower, it gets rewritten as it goes. **Step by** its
  own **Rate**, the tones' beating, or hits in the input.
- **Tube:** **From tones** is how much of the tones goes in, **From input** how loud a voice is. **Length**, **Listen** (where along it the microphone is: you can
  drag it on the screen), **Ring**, **Strain** and **Ends** (open, or shut at one end or both). **Strike** hits it like a bell, tuned
  to the tube, and the drone gives way. **Damp** is a hand on it.
- **Output:** **Sift** drops the quieter overtones first, until only the strongest are left. Then the levels of the tones, the
  tube and the room, and which **Room**.
- **Level:** the meter, **Voice** and **Volume**. All the way down is silent.
- **FINE** (CC 99): while it is held, the knobs on your MIDI controller move in fine steps.

Sift takes 85 ms to work. While it is up, or the grid is turned up into it, everything is heard that much later. Leave it at 0 to
play Strike in time.

Hold Shift while dragging for fine control, and double-click a control to reset it. Right-click a control to learn a MIDI CC.
A control's tooltip has its CC; the grid's own knobs have none until you give them one. To patch a row from a controller (CC 91 to 95), keep the window open: press, then move the
control it should have.
Every control, its range and default: [docs/CONTROLS.md](docs/CONTROLS.md). Default CCs:
[source/capsules/sine-of-our-times/midi-map.json](source/capsules/sine-of-our-times/midi-map.json).

## Build it

It is a JUCE plugin made from [Open Starter](https://github.com/thegdyne/open-starter) and
[Pamplejuce](https://github.com/sudara/pamplejuce).

- macOS: `scripts/build-local.sh` builds and installs the AU and the VST3, and validates the AU.
  `scripts/package-mac.sh` makes the release zip.
- Linux: [docs/LINUX.md](docs/LINUX.md), or `scripts/release.sh` for the `.deb` and the tarball.
- Tests: `scripts/auto-test.sh` tests every push to `sine-of-our-times-next` on your own Mac: the unit tests, then the plugin played
  in a test host.
- How the code works: [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md). Contributing: [CONTRIBUTING.md](CONTRIBUTING.md).
- The browser sketch it was made from, with sound: [sketch.html](source/capsules/sine-of-our-times/handoff/sketch.html). Download it
  and open it in Chrome.

## Licence

[AGPL-3.0](LICENSE).
