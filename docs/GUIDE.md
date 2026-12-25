# Sine of Our Times: how to play it, and how it works

It’s a drone that plays by itself. Three tones ring a tube of air, and if you talk into it, the drone says your words.

![The Sine of Our Times panel](images/panel.jpg)

The first three sections get it going. After that comes how it works, then how to make it turn its own dials. That last job belongs to the white **Modulation** panel, which does nothing until you turn its knobs up, so leave it alone until then.

- **To turn a dial,** drag it up or down. Hold Shift for fine movement. Double-click to put it back where it started.
- **The dials are marked 0 to 10** whatever they control. The real value shows at the top right of the screen as you turn.
- **Rest the pointer on anything** and it tells you what it does.

## Get a sound

1. Turn **Pitch** a little and let go. After a couple of seconds, the top right of the screen shows how far you are from the tube’s nearest note, in cents. There are 100 cents in a semitone.
2. Turn **Length** to close that gap, pausing to let the reading come back. Within 12 cents it says “In step”. That’s where the tube rings loudest.
3. Turn **Beat** from slow to fast. That’s the throb.
4. Bring up **Fold**, then **Strain**, for a rougher sound. Past 7 on Strain, the tube starts to feed itself.

**Reset** on a panel puts its dials back.

## Ring the bell

Press **Strike**. The drone drops back to let it through. Turn **Ring** up and press it again: the note hangs on for longer. Hold **Damp** to choke it. Then change **Length** and strike once more. The bell is tuned to the tube, so its note moves too.

## Speak through it

1. **Put headphones on.** Through speakers, the microphone picks up the drone and it feeds back.
2. The microphone starts muted. Go to **Options**, then **Audio/MIDI Settings**, and untick **Mute audio input**.
3. Read something aloud, and turn these while you do:

| Turn this | What happens to your voice |
| --- | --- |
| **Voice** (under the meter) | At 0 it’s your own voice. Fully up, the drone says it |
| **From input** | How loud you are |
| **Length** | The size of the throat: short is small and bright, long is big and dark |
| **Ring** | From clipped words to words that hang on as a chord |
| **Pitch** and **Interval** | The chord you’re spoken on |
| **Fold** | How bright that chord is |
| **Strain** | Breaks the words up |

## How it’s built

Nothing here is a recording. The tube is a calculation of a wave bouncing in air, done tens of thousands of times a second, and the screen draws that same wave.

It’s laid out like a modular synth: separate parts, each with one job, wired together. There are four kinds.

- **Sources of sound:** three sine waves, **Strike** and your voice.
- **Things that ring:** the tube, the bell, and a second tube for your voice.
- **Things that change the tone:** **Fold**, **Strain**, the vocoder, **Sift** and **Room**.
- **Things that only move dials:** **Drift** and **Memory**, by way of the **Modulation** panel. They make no sound.

### Signal flow

Read it from the top down. The grey arrows carry sound. The blue ones carry movement, and that only turns dials.

<img src="images/guide-signal-flow.svg" width="400" alt="Signal flow: tones, tube, bell and voice meet at two faders, then Sift, Room and Volume. Modulation only turns dials">

A few short cuts aren’t drawn. Strike’s knock and your voice both go into the drone’s tube as well, and your voice rings the bell a little. The drone ducks under each of them to make room.

The parts below are in the order the sound meets them. The first three are the drone itself, and these four pictures show what each does to the wave.

<img src="images/guide-waves.svg" width="400" alt="Four waves: one sine, two almost the same added, a folded sine, and a wave held in a tube">

### Three sine waves (Tones)

A sine wave is one frequency and nothing else. Any other steady note is a stack of them. The lowest is the one you’d hum. The ones above it are its **overtones**, and their balance is what makes two instruments sound different on the same note. Sines have none, so the overtones here are nearly all made further down the line, where there’s a dial for them.

- **The first** is at **Pitch**. It starts at 82.4 Hz, the low E on a guitar.
- **The second** is higher by **Beat**. The two slide in and out of step, so they add up, then cancel. That’s called beating, and its speed is exactly the gap between them: 0.5 Hz apart gives one swell every two seconds. At the top, 18 Hz, the swells are too fast to count.
- **The third** is Pitch times **Interval**, which makes a chord: 1.5 is a fifth, 2 is an octave.

To hear them bare, turn **Fold** to 0, pull the **Tube** and **Space** faders down and push **Tones** up.

### The wavefolder (Fold)

Push a wave too hard through most equipment and its tops get cut off flat. A wavefolder bends them back down instead, and then back up, up to four times as you turn **Fold**. Every bend adds overtones. You can watch it happen under **Tones**, at the bottom left of the screen.

The wave then splits. One copy goes straight to the **Tones** fader. The other goes into the tube, as much as **From tones** lets in. So the tube still rings with the Tones fader at 0.

### The tube (a waveguide)

A waveguide models a tube as two waves, one travelling each way at the speed of sound, turned back at the ends. **Length** is how far they have to go.

As it opens, the tube is 4.16 m long. There and back takes 24 thousandths of a second, so a wave makes the trip 41 times a second. That is the tube’s lowest note, 41 Hz. It also rings at 2, 3 and 4 times that, and so on up.

Feed it one of those notes and each trip lines up with the last, so they build. Feed it something in between and they partly cancel. That’s all “In step” means. Pitch opens at twice 41 Hz, so it starts in step, and the fourth picture above is that note.

- **Ring** sets how little is lost on each trip. **Damp** takes out much more.
- **Ends** changes how the wave turns round. **Open** and **Shut** ring at every overtone. **Half**, with one end shut, drops an octave and keeps only the odd ones, as a clarinet does.
- **Strain** is a second wavefolder, inside the tube. The wave goes through it on every trip, so the louder the tube rings, the more it bends. A folded wave has a top it can’t pass, so even feeding itself, the tube can’t run away.
- **Listen** is a pair of microphones close together, shown as the blue line. Each overtone swings widely at some places in the tube and hardly at all at others, so every spot hears a different mix. Drag the line slowly from end to end.

### The bell (Strike)

The tube’s overtones are evenly spaced, so they fuse into one note. A bell’s aren’t, and you hear the clash. This one has nine, unevenly spaced, and the high ones die first, as they do in anything solid.

**Length** and **Ends** tune it to the tube, and **Ring** sets how long it lasts. Each of the nine is a pair set **Beat** apart, so the bell throbs along with the drone. The knock also pushes **Strain** up for a moment.

### Your voice (a vocoder)

Speech is a buzz from your vocal cords, shaped into words by your mouth. A vocoder keeps the shape and swaps the buzz for something else. Here, that’s the drone’s three notes.

It levels your voice first, so quiet words come up and loud ones are held down. Then it splits it into 22 bands, from low to high, and splits a brighter version of the three notes the same way. Each band of the notes is made as loud as that band of your voice, moment by moment. It adds a little hiss up high for sounds like “s” and “t”, which have no buzz to swap.

**Length** slides the bands up or down, which is what a smaller or bigger throat would do. The result rings a tube of its own, set by **Length**, **Ends**, **Ring** and **Listen**. **Voice** mixes that with you as you came in.

The bell and your voice both leave by the **Tube** fader. Pull it down and they go too.

### The way out

1. The **Tones** and **Tube** faders are added together.
2. **Sift** is a filter with an odd rule. Most cut the highs or the lows. This one cuts the quiet: it splits the sound into about 2,000 narrow slices, finds the loudest, and drops whatever is too far below it. It needs 85 ms to do that. At 0, with nothing on the grid turned up into it, the sound skips it and there’s no delay.
3. **Space** adds reverb on top, and **Room** picks one of seven.
4. **Volume** comes next, then a limiter that catches the peaks. So turning Volume down makes a hot sound cleaner as well as quieter.

## Routing the modulation

Modulation is one thing moving the setting of another. On this panel, the four columns are the sources, which move. The five rows are the targets, which get moved. The knob where they cross sets how far.

### One route: Drift into Length

1. Press **Reset** on Modulation.
2. Turn up the knob where the **Drift** column meets the **Tube Length** row. The Length dial starts to wander, and an orange light runs from where you set it to where it has got to.
3. Slide **Coupling**. It scales the whole grid at once, from nothing at **None** to full distance at **All**. It starts halfway.

The neon bar at the foot of each column shows what its source is sending. Half lit, it moves nothing. Climbing, it pushes up. Falling, it pulls down. So the target swings both ways from where you set it, and **a dial at 0 can only be pushed up**. Set it a little way in first.

Press **Example** for a fuller pattern. **Reset** clears it.

### Changing what goes where

- **Change a column:** press its name at the bottom, then click a display on the screen. The ones you can choose get a frame.
- **Change a row:** press its name on the right, then click a dial, fader, switch or button. The 20 you can choose light up.
- **Changed your mind?** Press the same name again, or Escape.

All the knobs on a row add up. Two rows on the same control add up as well. For scale: one knob fully up, with Coupling at All, moves Pitch by up to 7 semitones each way. With Coupling halfway, it’s half that.

### Drift, and the other six sources

The traditional source on a synth is an **LFO**, a low-frequency oscillator: a wave too slow to hear, used to move a dial up and down. Here **Drift** does that job. It never stops and needs nothing coming in, so reach for it first.

It isn’t a regular wave, though. It’s the Lorenz system, three equations that came out of weather modelling. The dot on the screen circles one side for a while, then crosses to the other, and never repeats. Nothing about it is random: each position follows exactly from the last. That’s chaos in the strict sense. One circle takes about three and a half seconds, and there’s no speed dial.

- **Drift** moves by itself. Good for slow, constant movement anywhere.
- **Tones beating** is the swell between the first two tones, at the speed of **Beat**. It’s the nearest thing to a plain LFO, in time with the throb.
- **Memory steps** moves a step at a time, at the speed of **Rate**. Good for jumps and patterns, such as steps in Pitch.
- **Tube level** is the tube ringing louder or softer than in the last few seconds. Good for feedback.
- **Overtones bright** is the sound getting brighter or duller than in the last few seconds. Good for feedback too.
- **Input level** is how loud you are. Good for words that push a dial or ring the bell.
- **Input bright** goes up for “s” and down for “ooo”. Good for consonants that change the sound.

**Memory** is an eight-bit shift register with its end joined to its start. On each step the eight lights move along one place, and the one that falls off the end comes back in at the front. **Hold** is how faithfully it comes back. Fully up, the loop of eight never changes. Lower, some lights get flipped, and the sound in the tube at that instant decides which. The last three lights, in red, set one of eight levels, and that’s what the grid follows. **Step by** can hand its clock to the beating or to your voice.

### Drift in two columns or more

Put Drift in a second column and you don’t get a copy. Each column gets its own **phase**: how far round a circle it is from the first, as an angle. They’re spread evenly from left to right, and the angle shows in the column’s name.

| Columns on Drift | Phases | What you get |
| --- | --- | --- |
| **1** | None | One movement |
| **2** | 0° and 180° | Opposites: one goes up as the other goes down |
| **3** | 0°, 120° and 240° | Three that take turns |
| **4** | 0°, 90°, 180° and 270° | Two pairs of opposites |

The circle is the dot’s own. 0° is how far right it is, 90° is how high it is, and other angles mix the two. Every column follows the same dot, so the movements belong together without matching.

<img src="images/guide-drift-phases.svg" width="400" alt="Drift in all four columns, at 0, 90, 180 and 270 degrees">

**Send each phase to a different control.** Turned up equally into the same row, they cancel out and nothing moves.

The other sources split up too. Tones beating is a true circle. Memory’s columns read the same eight steps from different places, like a round, so those don’t cancel. The other four have no circle to go round: 180° is the movement upside down, and 90° is the movement 0.3 seconds late.

### Try it: one Drift, then two, then four

Press **Reset** on Modulation first.

1. **One.** Turn up **Drift** into **Tube Length**, about a third of the way.
2. **Two.** Turn that knob back to 0. Press the column name **Memory steps**, then click **Drift** on the screen. The last two columns now say 0° and 180°. Set the **Fold** dial to about 3. Turn up 0° into **Tones Fold** and 180° into **Tube Strain**. As one bends the wave more, the other eases off.
3. **Four.** Leave those two knobs up. Put the first two columns on **Drift** the same way. With both done, they say 0° and 90°, and the last two say 180° and 270°. Press the row name **Tones Pitch** and click the **Listen** dial. Turn up 0° into **Tube Listen** and 90° into **Tube Length**.
4. Slide **Coupling** from None to All and back. Four dials, one hand.

### Two more patches

**Words that ring the bell.** Press **Reset**. Press the row name **Output Sift**, then click **Strike**. Press the column name **Tube level**, then click **Input level** on the screen. Turn up the knob where the two meet, and speak. Each time your voice rises, it strikes.

**A loop.** Press **Reset**, then turn up **Tube level** into **Tube Strain**. A louder tube bends its own wave more, which changes how loud it is, which moves Strain again. Nothing outside is driving it.

## Reading the screen

| What you see | What it is |
| --- | --- |
| **Orange line** | The wave in the tube right now |
| **Brown shape round it** | How far the air has been swinging at each spot. Where it pinches in, the air hardly moves |
| **Words at the top right** | How far Pitch is from the tube’s nearest note, or the value of the dial you just turned |
| **Blue line** | Where **Listen** is |
| **Tones** | The three tones added together, after Fold |
| **Overtones** | Everything in the sound, low on the left, high on the right. The ones Sift drops go dim |
| **Drift** | The dot, and where it has just been |
| **Memory** | The eight lights, and the level the last three make |
| **Input level** and **Input bright** | How loud your voice is, and how hissy |
| **Red dot** by a display | A column on the grid is following it |

## If you get lost

- **It’s a mess:** press **Reset** on each panel that has one. That leaves **Ends**, **Step by**, **Room**, **Voice** and **Volume** where they are.
- **No sound:** check **Volume** and the **Tones** and **Tube** faders are up. Then check the output in **Options**, **Audio/MIDI Settings**.
- **It ignores your voice:** check **Mute audio input** is unticked there, and that **Mute** at the top left of the panel is off.
- **The grid does nothing:** check **Coupling** isn’t at None. A column marked “no input” is waiting for your voice.
- **Everything sounds slightly late:** turn **Sift** down to 0. The grid can turn it up too, and **Example** does, so press **Reset** on Modulation.
