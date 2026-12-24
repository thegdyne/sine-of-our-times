# Controls reference

**Generated from the plugin. Do not edit by hand.** It is regenerated when someone runs this, not on every build, so it can be behind the code:

```bash
scripts/run-in-container.sh ./build-linux/Tests "[.write-controls-doc]"
```

How the signal path works: [ARCHITECTURE.md](ARCHITECTURE.md). Default MIDI CCs: the capsule's `midi-map.json` (`source/capsules/<name>/midi-map.json`).

## Every parameter

| Control | Id | Type | Range | Default |
|---|---|---|---|---|
| Pitch | `pitch` | Knob | 32 to 440 Hz | 82.4 Hz |
| Interval | `interval` | Knob | 1 to 4 x | 1.5 x |
| Beat | `beat` | Knob | 0 to 18 Hz | 0.5 Hz |
| Fold | `fold` | Knob | 0 to 100 % | 0 % |
| From Tones | `drive` | Knob | 0 to 100 % | 60 % |
| From Input | `tube_input` | Knob | 0 to 100 % | 70 % |
| Length | `length` | Knob | 0.3 to 8.5 m | 4.2 m |
| Listen | `place` | Knob | 2 to 98 % | 21 % |
| Ring | `ring` | Knob | 0.1 to 30 s | 4 s |
| Strain | `strain` | Knob | 0 to 100 % | 30 % |
| Rate | `rate` | Knob | 0.1 to 12 Hz | 1.5 Hz |
| Hold | `hold` | Knob | 0 to 100 % | 80 % |
| Sift | `sift` | Knob | 0 to 100 % | 0 % |
| Tones Level | `tones_level` | Knob | 0 to 100 % | 35 % |
| Tube Level | `tube_level` | Knob | 0 to 100 % | 80 % |
| Space Level | `space_level` | Knob | 0 to 100 % | 30 % |
| Coupling | `coupling` | Knob | 0 to 100 % | 50 % |
| Volume | `volume` | Knob | -60 to 6 dB | 0 dB |
| Input | `input_level` | Knob | -24 to 12 dB | 0 dB |
| Column 1 to Row 1 | `col1_row1` | Knob | 0 to 100 % | 0 % |
| Column 1 to Row 2 | `col1_row2` | Knob | 0 to 100 % | 0 % |
| Column 1 to Row 3 | `col1_row3` | Knob | 0 to 100 % | 0 % |
| Column 1 to Row 4 | `col1_row4` | Knob | 0 to 100 % | 0 % |
| Column 1 to Row 5 | `col1_row5` | Knob | 0 to 100 % | 0 % |
| Column 2 to Row 1 | `col2_row1` | Knob | 0 to 100 % | 0 % |
| Column 2 to Row 2 | `col2_row2` | Knob | 0 to 100 % | 0 % |
| Column 2 to Row 3 | `col2_row3` | Knob | 0 to 100 % | 0 % |
| Column 2 to Row 4 | `col2_row4` | Knob | 0 to 100 % | 0 % |
| Column 2 to Row 5 | `col2_row5` | Knob | 0 to 100 % | 0 % |
| Column 3 to Row 1 | `col3_row1` | Knob | 0 to 100 % | 0 % |
| Column 3 to Row 2 | `col3_row2` | Knob | 0 to 100 % | 0 % |
| Column 3 to Row 3 | `col3_row3` | Knob | 0 to 100 % | 0 % |
| Column 3 to Row 4 | `col3_row4` | Knob | 0 to 100 % | 0 % |
| Column 3 to Row 5 | `col3_row5` | Knob | 0 to 100 % | 0 % |
| Column 4 to Row 1 | `col4_row1` | Knob | 0 to 100 % | 0 % |
| Column 4 to Row 2 | `col4_row2` | Knob | 0 to 100 % | 0 % |
| Column 4 to Row 3 | `col4_row3` | Knob | 0 to 100 % | 0 % |
| Column 4 to Row 4 | `col4_row4` | Knob | 0 to 100 % | 0 % |
| Column 4 to Row 5 | `col4_row5` | Knob | 0 to 100 % | 0 % |
| Voice | `voice_mix` | Knob | 0 to 100 % | 75 % |
| Ends | `ends` | Steps | Open, Half, Shut | Open |
| Step By | `clock` | Steps | Rate, Tones, Input | Rate |
| Room | `space` | Steps | Room, Chamber, Hall, Plate, Spring, Shimmer, Space | Hall |
| Column 1 Source | `col1_source` | Steps | Tones Beating, Tube Level, Overtones Bright, Drift, Memory Steps, Input Level, Input Bright | Tones Beating |
| Column 2 Source | `col2_source` | Steps | Tones Beating, Tube Level, Overtones Bright, Drift, Memory Steps, Input Level, Input Bright | Tube Level |
| Column 3 Source | `col3_source` | Steps | Tones Beating, Tube Level, Overtones Bright, Drift, Memory Steps, Input Level, Input Bright | Memory Steps |
| Column 4 Source | `col4_source` | Steps | Tones Beating, Tube Level, Overtones Bright, Drift, Memory Steps, Input Level, Input Bright | Drift |
| Row 1 Target | `row1_target` | Steps | Pitch, Interval, Beat, Fold, From Tones, From Input, Length, Listen, Ring, Strain, Rate, Hold, Sift, Tones Level, Tube Level, Space Level, Coupling, Room, Strike, Damp | Pitch |
| Row 2 Target | `row2_target` | Steps | Pitch, Interval, Beat, Fold, From Tones, From Input, Length, Listen, Ring, Strain, Rate, Hold, Sift, Tones Level, Tube Level, Space Level, Coupling, Room, Strike, Damp | Fold |
| Row 3 Target | `row3_target` | Steps | Pitch, Interval, Beat, Fold, From Tones, From Input, Length, Listen, Ring, Strain, Rate, Hold, Sift, Tones Level, Tube Level, Space Level, Coupling, Room, Strike, Damp | Length |
| Row 4 Target | `row4_target` | Steps | Pitch, Interval, Beat, Fold, From Tones, From Input, Length, Listen, Ring, Strain, Rate, Hold, Sift, Tones Level, Tube Level, Space Level, Coupling, Room, Strike, Damp | Strain |
| Row 5 Target | `row5_target` | Steps | Pitch, Interval, Beat, Fold, From Tones, From Input, Length, Listen, Ring, Strain, Rate, Hold, Sift, Tones Level, Tube Level, Space Level, Coupling, Room, Strike, Damp | Sift |
| Input Mute | `input_mute` | Switch | Off, On | Off |
| Strike | `strike` | Switch | Off, On | Off |
| Damp | `damp` | Switch | Off, On | Off |
| Column 1 Next Source | `col1_patch` | Switch | Off, On | Off |
| Column 2 Next Source | `col2_patch` | Switch | Off, On | Off |
| Column 3 Next Source | `col3_patch` | Switch | Off, On | Off |
| Column 4 Next Source | `col4_patch` | Switch | Off, On | Off |
| Row 1 Patch | `row1_patch` | Switch | Off, On | Off |
| Row 2 Patch | `row2_patch` | Switch | Off, On | Off |
| Row 3 Patch | `row3_patch` | Switch | Off, On | Off |
| Row 4 Patch | `row4_patch` | Switch | Off, On | Off |
| Row 5 Patch | `row5_patch` | Switch | Off, On | Off |
| Tones Reset | `tones_reset` | Switch | Off, On | Off |
| Memory Reset | `steps_reset` | Switch | Off, On | Off |
| Tube Reset | `tube_reset` | Switch | Off, On | Off |
| Modulation Reset | `web_reset` | Switch | Off, On | Off |
| Modulation Example | `web_example` | Switch | Off, On | Off |
| Output Reset | `heard_reset` | Switch | Off, On | Off |
| Fine | `fine` | Switch | Off, On | Off |
