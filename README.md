# Sine of Our Times

A drone instrument by Rumination Lab, with the look of old laboratory equipment. Three tones ring a tube of air, and a grid lets
anything that moves in it move almost any control: press a row, click a dial; press a column, click a display. It plays by itself,
and whatever you send it rings the tube too.

Not released yet.

## In Logic

Make a software instrument track and choose **AU MIDI-controlled Effects**, **Rumination Lab**, **Sine of Our Times** in its Instrument
slot. It sounds straight away. To send a track through the tube, pick it in **Side Chain** at the top of the plugin's window.

## Build

On a Mac: `git submodule update --init --recursive`, then `scripts/build-local.sh`. `scripts/test-plugin.sh` tests it as well.
How it works: [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md). What it does: [docs/SPEC.md](docs/SPEC.md).

Made with [Open Starter](https://github.com/thegdyne/open-starter). Licence: [LICENSE](LICENSE).
