#pragma once

#include "../../library/rumination-lab/sound/Frame.h"
#include "../../library/rumination-lab/sound/Glide.h"
#include "../../library/rumination-lab/sound/Lorenz.h"
#include "../../library/rumination-lab/sound/Onset.h"
#include "../../library/rumination-lab/sound/Reverb.h"
#include "Voice.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <utility>
#include <vector>

// The sound of Sine of Our Times, the same as the sketch's (handoff/sketch.html): three tones, through a folder, into a
// tube of air, then Sift, a room, the volume and a ceiling, with a grid that lets any of seven things move any of twenty
// controls. What comes in is said by the drone (Voice.h). It works in blocks of 128 samples, as the sketch did; Capsule.h fills them from whatever the host sends.
//
// The tube is a digital waveguide: two delay lines, one for the wave going each way, joined at the ends. It runs at twice
// the rate, as the fold in it makes overtones. The fold is a sine, which can't get louder than its top, so nothing the
// controls do can make the tube run away.
namespace capsule
{
inline constexpr std::size_t blockSize = 128;

// What a column can follow, in the order of its parameter's options.
enum Source : std::size_t { fromBeating, fromTube, fromOvertones, fromDrift, fromMemory, fromLoudness, fromBrightness, sourceCount };
// What a row can move, the same.
enum Target : std::size_t { toPitch, toInterval, toBeat, toFold, toDrive, toTubeInput, toLength, toPlace, toRing, toStrain, toRate, toHold, toSift,
                            toTonesLevel, toTubeLevel, toSpaceLevel, toCoupling, toRoom, toStrike, toDamp, targetCount };
inline constexpr std::size_t columnCount = 4, rowCount = 5;

// A control's range and its dial's curve, and how far it goes when pushed fully: in octaves (up and down by the same
// ratio), or as a share of its travel. low and high are how far the sound lets it go past its dial.
struct Travel
{
    double min, max, skew, octaves, share, low, high;
};
inline constexpr std::array<Travel, targetCount> travels { {
    { 32.0, 440.0, 0.3, 7.0 / 12.0, 0.0, 20.0, 1200.0 },   // Pitch
    { 1.0, 4.0, 0.6, 0.5, 0.0, 1.0, 4.0 },                 // Interval
    { 0.02, 18.0, 0.3, 2.0, 0.0, 0.005, 18.0 },            // Beat
    { 0.0, 1.0, 1.0, 0.0, 0.5, 0.0, 1.0 },                 // Fold
    { 0.0, 1.0, 1.0, 0.0, 0.6, 0.0, 1.0 },                 // From tones
    { 0.0, 1.0, 1.0, 0.0, 0.6, 0.0, 1.0 },                 // From input
    { 0.3, 8.5, 0.45, 0.8, 0.0, 0.2, 14.0 },               // Length
    { 0.02, 0.98, 1.0, 0.0, 0.4, 0.02, 0.98 },             // Listen
    { 0.1, 30.0, 0.35, 2.5, 0.0, 0.1, 30.0 },              // Ring
    { 0.0, 1.0, 1.0, 0.0, 0.55, 0.0, 1.0 },                // Strain
    { 0.1, 12.0, 0.4, 2.0, 0.0, 0.05, 24.0 },              // Rate
    { 0.0, 1.0, 1.0, 0.0, 0.5, 0.0, 1.0 },                 // Hold
    { 0.0, 1.0, 1.0, 0.0, 0.7, 0.0, 1.0 },                 // Sift
    { 0.0, 1.0, 1.0, 0.0, 0.6, 0.0, 1.0 },                 // Tones level
    { 0.0, 1.0, 1.0, 0.0, 0.6, 0.0, 1.0 },                 // Tube level
    { 0.0, 1.0, 1.0, 0.0, 0.6, 0.0, 1.0 },                 // Space level
    { 0.0, 1.0, 1.0, 0.0, 0.6, 0.0, 1.0 },                 // Coupling
    { 0.0, 6.0, 1.0, 0.0, 0.6, 0.0, 6.0 },                 // Room
    { 0.0, 1.0, 1.0, 0.0, 0.0, 0.0, 1.0 },                 // Strike
    { 0.0, 1.0, 1.0, 0.0, 1.0, 0.0, 1.0 }                  // Damp
} };

// Strike has a body of its own, as the tube is ringing too hard already for a hit in it to be heard: a bell's partials, in
// tune with the tube (Length, Ends), for as long as Ring says, and choked by Damp. Each is a pair, Beat apart and one softer,
// so the hit swells as the tones do. The drone gives way to it and comes back.
struct Bell
{
    static constexpr std::array<double, 9> ratios { 0.5, 1.0, 1.19, 1.5, 2.0, 2.74, 3.76, 5.4, 8.93 };   // times twice the tube's own lowest note
    static constexpr double contact = 3.0;   // ms the blow touches for
    static constexpr double grit = 0.5;      // noise in it
    static constexpr double bend = 0.03;     // how far the pitch is pushed up as it lands
    static constexpr double fall = 0.3;      // how much sooner the high partials die
    static constexpr double duck = 0.65;     // how far the drone gives way
    static constexpr double surge = 0.4;     // how much Strain the hit adds to the tube for a moment
    static constexpr double gain = 0.17;
};

// The controls as set. Percentages are 0 to 1 here.
struct Controls
{
    std::array<double, targetCount> set { 82.4, 1.5, 0.55, 0.0, 0.6, 0.7, 4.16, 0.21, 4.0, 0.3, 1.5, 0.8, 0.0, 0.35, 0.8, 0.3, 0.5, 2.0, 0.0, 0.0 };
    std::array<std::array<double, rowCount>, columnCount> sends {};
    std::array<std::size_t, columnCount> sources { fromBeating, fromTube, fromMemory, fromDrift };
    std::array<std::size_t, rowCount> targets { toPitch, toFold, toLength, toStrain, toSift };
    int ends = 0;    // 0 Open, 1 Half, 2 Shut
    int clock = 0;   // what steps the memory: 0 Rate, 1 Tones, 2 Input
    double volumeDb = 0.0;
    double voiceMix = 0.75;   // Voice.h
};

class Sound
{
public:
    static constexpr std::size_t size = 4096;   // of Sift's frames, and how late the sound is through it
    static constexpr std::size_t points = 120, barCount = 90, wavePoints = 180;
    using Block = std::array<double, blockSize>;

    // For the page. Each list is as the sketch's screen has it.
    struct Pictures
    {
        std::array<double, points> shape {}, swing {};       // the wave in the tube at each place, and how far it has swung there
        std::array<double, wavePoints> wave {};              // two turns of the tones, after Fold
        std::array<double, barCount> bars {}, open {};       // the overtones in dB, and what Sift lets through
    };

    // Once, before anything else. seed: where the drift and the noise start, so two copies don't move alike. 0 is the sketch's.
    void prepare (double newRate, std::uint32_t seed)
    {
        rate = newRate;
        fast = rate * static_cast<double> (over);
        per48 = 48000.0 / rate;

        // For coming back down to the host's rate: a windowed sinc at half of it.
        auto sum = 0.0;
        for (std::size_t i = 0; i < tapCount; ++i)
        {
            const auto x = static_cast<double> (i) - 23.0, angle = pi * x * 0.46;
            const auto s = i == 23 ? 1.0 : std::sin (angle) / angle;
            taps[i] = s * (0.42 + 0.5 * std::cos (pi * x / 24.0) + 0.08 * std::cos (2.0 * pi * x / 24.0));
            sum += taps[i];
        }
        for (auto& tap : taps)
            tap /= sum;

        for (auto* line : { &rightLine, &leftLine })
            line->assign (lineSize, 0.0);
        for (auto* held : { &inLeft, &inRight, &outLeft, &outRight, &re, &im, &window })
            held->assign (size, 0.0);
        gain.assign (size / 2 + 1, 1.0);
        cosine.assign (size / 2, 0.0);
        sine.assign (size / 2, 0.0);
        reversed.assign (size, 0);
        for (std::size_t i = 0; i < size; ++i)
        {
            window[i] = 0.5 - 0.5 * std::cos (twoPi * static_cast<double> (i) / static_cast<double> (size));
            for (std::size_t bit = 1; bit < size; bit *= 2)
                if ((i & bit) != 0)
                    reversed[i] |= size / 2 / bit;
        }
        for (std::size_t i = 0; i < size / 2; ++i)
        {
            cosine[i] = std::cos (twoPi * static_cast<double> (i) / static_cast<double> (size));
            sine[i] = -std::sin (twoPi * static_cast<double> (i) / static_cast<double> (size));
        }
        // The screen's bars: 30 Hz to 12 kHz, evenly in octaves.
        for (std::size_t i = 0; i <= barCount; ++i)
            edges[i] = std::max (std::size_t { 1 }, static_cast<std::size_t> (std::lround (30.0 * std::pow (400.0, static_cast<double> (i) / static_cast<double> (barCount)) * static_cast<double> (size) / rate)));
        weighTo = 4687.5 * static_cast<double> (size) / rate;
        pictures.bars.fill (-90.0);
        pictures.open.fill (1.0);

        for (auto& past : behind)
            past.assign (static_cast<std::size_t> (std::max (1L, std::lround (0.3 * rate / static_cast<double> (blockSize)))), 0.0);
        for (auto& reverb : rooms)
            reverb.prepare (rate);
        listening = listenFor = static_cast<int> (10.0 * rate);
        emptying = emptyIn = static_cast<int> (30.0 * rate);
        onset.prepare (rate);
        speech.prepare (rate);

        // The chaos starts close to a still point: let it swing out before anyone listens.
        for (int i = 0; i < 16000 + static_cast<int> (seed % 20000u); ++i)
            chaos.advance (32.0 / 48000.0, 4.0);
        random = 20261224u ^ (seed * 2654435769u);
        if (random == 0u)
            random = 1u;

        // The tube's end is a low-pass: its step at 48 kHz, and how late that makes the wave.
        dull = at48 (0.76);
        lateness = 0.3 * ((1.0 - dull) / dull) / ((1.0 - 0.76) / 0.76);
        still = std::pow (0.9998, per48);
        slowly = at48 (0.0005);
        centring = at48 (0.001);
        easing = at48 (0.002);
        rests = std::pow (0.985, per48);
        siftStep = at48 (0.35);
        topFalls = std::pow (0.9, per48);
        duckIn = 1.0 - std::exp (-1.0 / (0.004 * rate));
        duckBack = std::exp (-1.0 / (0.45 * rate));
        bellFades = std::exp (-1.0 / (0.12 * rate));
    }

    // One block. The controls are read at its start.
    void process (const Block& inputLeft, const Block& inputRight, Block& left, Block& right, const Controls& c) noexcept
    {
        if (! started)
        {
            started = true;
            now = c.set;
        }
        const auto beating = std::cos (phase2 - phase1);
        listen (inputLeft, inputRight, c, beating);
        sifting = needsSift (c);
        if (! chose)
        {
            chose = true;
            sifted = sifting ? 1.0 : 0.0;
        }
        follow (c);
        moveControls (c);
        ringTube (inputLeft, inputRight, c);
        if ((since += blockSize) >= hop)
        {
            since = 0;
            siftFrame();
        }
        finish (left, right, c);
        draw();
    }

    // What the page shows.
    Pictures pictures;
    const std::array<double, sourceCount>& sending() const noexcept { return sent; }
    const std::array<double, columnCount>& turned() const noexcept { return columns; }
    const std::array<double, targetCount>& places() const noexcept { return shownPlaces; }
    // Where the drift is: across, and up.
    std::array<double, 2> drift() const noexcept { return { chaosNow[0], chaosNow[2] }; }
    // As a VU meter has it: 0 is -12 dB full scale, and each end is 12 dB from it.
    double loudness() const noexcept { return std::clamp ((10.0 * std::log10 (power + 1e-9) + 12.0) / 12.0, -1.0, 1.0); }
    double pitchNow() const noexcept { return pitch; }
    double lengthNow() const noexcept { return length; }
    double placeNow() const noexcept { return place; }
    int memoryNow() const noexcept { return static_cast<int> (memory); }
    double stepNow() const noexcept { return stepShown; }

private:
    static constexpr double pi = std::numbers::pi, twoPi = 2.0 * std::numbers::pi, soundSpeed = 343.0;
    static constexpr std::size_t over = 2, lineSize = 32768, lineMask = lineSize - 1, hop = size / 4, tapCount = 47;
    using Line = std::vector<double>;
    using Mic = std::array<double, 2 * tapCount>;   // written twice over, so a run of tapCount never wraps

    // Sift needs 85 ms of sound to tell low notes apart, so the sound goes round it while its dial is at 0 and nothing in
    // the grid is turned up into it.
    static bool needsSift (const Controls& c) noexcept
    {
        if (c.set[toSift] > 0.002)
            return true;
        if (c.set[toCoupling] <= 0.0)
            return false;
        for (std::size_t row = 0; row < rowCount; ++row)
            if (c.targets[row] == toSift)
                for (const auto& column : c.sends)
                    if (column[row] > 0.0)
                        return true;
        return false;
    }

    static double unit (double x) noexcept { return std::clamp (x, 0.0, 1.0); }
    // A step given at 48 kHz, for this rate.
    double at48 (double given) const noexcept { return 1.0 - std::pow (1.0 - given, per48); }
    // The step in one block for something that takes this long.
    double ease (double seconds) const noexcept { return 1.0 - std::exp (-static_cast<double> (blockSize) / rate / seconds); }

    double noise() noexcept
    {
        random ^= random << 13;
        random ^= random >> 17;
        random ^= random << 5;
        return static_cast<double> (random) / 2147483648.0 - 1.0;
    }

    // The sound `back` samples ago, between samples too.
    static double tapAt (const Line& line, std::size_t head, double back) noexcept
    {
        const auto from = static_cast<double> (head) - std::max (1.0, back) + static_cast<double> (lineSize);
        const auto i = static_cast<std::size_t> (from);
        const auto f = from - static_cast<double> (i);
        const auto a = line[(i - 1) & lineMask], b = line[i & lineMask], d = line[(i + 1) & lineMask], e = line[(i + 2) & lineMask];
        if (back < 2.0)
            return b + (d - b) * f;
        return b + 0.5 * f * (d - a + f * (2.0 * a - 5.0 * b + 4.0 * d - e + f * (3.0 * (b - d) + e - a)));
    }

    // The folder: a sine over the wave. Up to a quarter turn it only rounds the tops; past that they come back down, and
    // with more, up again. deep is how many radians the loudest top goes.
    static double deepOf (double amount) noexcept { return 0.25 + 13.2 * std::pow (std::max (0.0, amount), 0.95); }
    static double folded (double x, double depth) noexcept { return std::sin (x * depth) / std::min (depth, 1.35); }

    // One step of the memory. The bit that falls off the end comes back in at the front, or the opposite of it: how likely
    // is Hold, and which it is comes from the sound in the tube at that instant.
    void remember (double hold) noexcept
    {
        const auto here = std::abs (rightLine[(at - 1) & lineMask]) * 977.3 + (phase3 + 3.0 * phase1) * 1.618, dice = here - std::floor (here);
        const auto last = (memory >> 7) & 1u, flip = dice < 0.5 * (1.0 - hold) * (1.0 - hold) ? 1u : 0u;
        memory = ((memory << 1) | (last ^ flip)) & 255u;
        if (hold < 1.0 && (memory == 0u || memory == 255u))
            memory ^= 1u;
        step = static_cast<double> ((memory >> 5) & 7u) / 3.5 - 1.0;
    }

    // What comes in, the memory's clock, and what each source is doing, -1 to 1 (Input level 0 to 1).
    void listen (const Block& inputLeft, const Block& inputRight, const Controls& c, double beating) noexcept
    {
        auto loudest = 0.0;
        auto heard = false;
        for (std::size_t i = 0; i < blockSize; ++i)
        {
            const auto peak = std::max (std::abs (inputLeft[i]), std::abs (inputRight[i]));
            loudest = std::max (loudest, peak);
            heard = onset.tick (peak, 0.6) || heard;
        }
        voice += (std::min (1.0, loudest * 2.2) - voice) * ease (loudest * 2.2 > voice ? 0.015 : 0.45);

        auto tick = false;
        turn += now[toRate] * static_cast<double> (blockSize) / rate;
        if (turn >= 1.0)
        {
            turn -= std::floor (turn);
            tick = c.clock == 0;
        }
        tick = tick || (c.clock == 1 && beating >= 0.0 && beatWas < 0.0) || (c.clock == 2 && heard);
        beatWas = beating;
        if (tick)
            remember (now[toHold]);
        stepShown += (step - stepShown) * ease (0.012);

        // Drift is the library's chaos.
        for (int i = 0; i < 4; ++i)
            chaos.advance (32.0 / rate, 0.3);
        const auto position = chaos.sources();
        for (std::size_t i = 0; i < 3; ++i)
            chaosNow[i] = static_cast<double> (position[i]);

        // Input bright weighs what is above about 2.5 kHz against all of it, and is 0 when nothing comes in.
        const auto reach = 1.0 - std::exp (-twoPi * 2500.0 / rate);
        auto above = 0.0, whole = 1e-9;
        for (std::size_t i = 0; i < blockSize; ++i)
        {
            const auto in = 0.5 * (inputLeft[i] + inputRight[i]);
            low += (in - low) * reach;
            above += (in - low) * (in - low);
            whole += in * in;
        }
        hissing += (above / static_cast<double> (blockSize) - hissing) * ease (0.02);
        body += (whole / static_cast<double> (blockSize) - body) * ease (0.02);
        if (! knowsMiddle && middle > 0.0)
        {
            knowsMiddle = true;
            usualMiddle = middle;
        }
        if (knowsMiddle)
            usualMiddle += (middle - usualMiddle) * ease (2.5);

        const auto share = std::sqrt (std::max (0.0, hissing) / (body + 1e-9));
        sent[fromBeating] = beating;
        sent[fromTube] = std::tanh (2.5 * std::log2 ((level + 0.003) / (usual + 0.003)));
        sent[fromOvertones] = std::tanh (1.6 * (middle - usualMiddle));
        sent[fromDrift] = chaosNow[0];
        sent[fromMemory] = stepShown;
        sent[fromLoudness] = voice;
        sent[fromBrightness] = std::min (1.0, voice * 5.0) * (2.0 * unit ((share - 0.12) / 0.6) - 1.0);
    }

    // Columns on the same source are spread evenly round the circle. The beating really is a circle. The memory is a loop
    // of eight, so its columns read it from different places, like a canon. Drift goes round its own two sides. The rest
    // have no cycle: 180 degrees is them upside down, and 90 is them 0.3 s behind.
    void follow (const Controls& c) noexcept
    {
        behindAt = (behindAt + 1) % behind[0].size();
        for (std::size_t column = 0; column < columnCount; ++column)
        {
            const auto source = c.sources[column];
            auto same = 0, before = 0;
            for (std::size_t k = 0; k < columnCount; ++k)
                if (c.sources[k] == source)
                {
                    ++same;
                    before += k < column ? 1 : 0;
                }
            const auto part = static_cast<double> (before) / static_cast<double> (same);
            const auto on = static_cast<unsigned> (std::lround (8.0 * part));
            const auto read = (((memory << on) | (memory >> (8u - on))) & 255u) >> 5;
            stepOf[column] += (static_cast<double> (read) / 3.5 - 1.0 - stepOf[column]) * ease (0.012);
            if (before == 0)
                columns[column] = sent[source];
            else if (source == fromMemory)
                columns[column] = stepOf[column];
            else
            {
                const auto aside = source == fromBeating ? -std::sin (phase2 - phase1) : source == fromDrift ? chaosNow[2] : behind[source][behindAt];
                columns[column] = std::clamp (sent[source] * std::cos (twoPi * part) + aside * std::sin (twoPi * part), -1.0, 1.0);
            }
        }
        for (std::size_t k = 0; k < sourceCount; ++k)
            behind[k][behindAt] = sent[k];
    }

    // The grid: each column moves what its row is patched to as far as its knob, and all of it as far as Coupling. Rows
    // patched to the same thing add up.
    void moveControls (const Controls& c) noexcept
    {
        std::array<double, targetCount> push {};
        auto weight = 0.0;   // how far the knobs into Strike are turned up, which is how hard it is hit
        for (std::size_t row = 0; row < rowCount; ++row)
            for (std::size_t column = 0; column < columnCount; ++column)
            {
                push[c.targets[row]] += c.sends[column][row] * columns[column];
                if (c.targets[row] == toStrike)
                    weight += c.sends[column][row];
            }
        // Coupling can be moved too, but only as far as its own slider lets it, so None is always none.
        const auto set = c.set[toCoupling], coupling = unit (set + 0.6 * set * push[toCoupling]);
        for (std::size_t i = 0; i < targetCount; ++i)
            push[i] *= i == toCoupling ? set : coupling;
        weight *= coupling;

        for (std::size_t i = 0; i < targetCount; ++i)
        {
            const auto& t = travels[i];
            const auto moved = t.octaves > 0.0 ? c.set[i] * std::exp2 (push[i] * t.octaves) : c.set[i] + push[i] * t.share * (t.max - t.min);
            now[i] = std::clamp (moved, t.low, t.high);
            shownPlaces[i] = std::pow (unit ((now[i] - t.min) / (t.max - t.min)), t.skew);
        }

        // Strike is hit each time what drives it rises. turnedAt is the lowest it has been since the last hit, or the
        // highest since it was ready, so words close together all count.
        flash *= std::exp (-static_cast<double> (blockSize) / rate / 0.09);
        if (weight > 0.01)
        {
            const auto drives = push[toStrike] / weight;
            turnedAt = ready ? std::min (turnedAt, drives) : std::max (turnedAt, drives);
            if (! ready && drives < turnedAt - 0.2)
            {
                ready = true;
                turnedAt = drives;
            }
            else if (ready && drives > turnedAt + 0.25)
            {
                ready = false;
                turnedAt = drives;
                hit = blown = std::max (hit, std::min (1.0, 0.3 + 0.7 * weight));
                flash = 1.0;
            }
        }
        shownPlaces[toStrike] = flash;

        roomPushed = std::abs (push[toRoom]) > 1e-9;
        // Room goes to another once it is well past halfway there, so it doesn't flicker between two.
        if (room < 0 || std::abs (push[toRoom]) < 1e-9)
            room = static_cast<int> (std::lround (c.set[toRoom]));
        else if (std::abs (now[toRoom] - static_cast<double> (room)) > 0.6)
            room = static_cast<int> (std::lround (now[toRoom]));
        shownPlaces[toRoom] = static_cast<double> (room) / 6.0;

        // The Strike button. A hit is a short burst of noise into the tube as well.
        const auto pressed = c.set[toStrike] >= 0.5;
        if (pressed && ! wasPressed)
            hit = blown = 1.0;
        wasPressed = pressed;
    }

    // Once a block: a new blow, and where the bell's partials are now.
    void tuneBell (const Controls& c) noexcept
    {
        if (blown > 0.0)
        {
            blowForce = blown;
            blowAt = 0;
            blowLong = std::max (1, static_cast<int> (std::lround (Bell::contact * (1.35 - 0.5 * blown) * rate / 1000.0)));
            bellBend = Bell::bend * blown;
            duckTo = Bell::duck * std::sqrt (blown);
            surge = Bell::surge * blown;
            blown = 0.0;
        }
        const auto seconds = static_cast<double> (blockSize) / rate;
        bellBend *= std::exp (-seconds / 0.05);
        surge *= std::exp (-seconds / 0.35);
        const auto lowest = soundSpeed / length * (c.ends == 1 ? 0.5 : 1.0);   // twice the tube's own, an octave lower with one end shut
        for (std::size_t k = 0; k < partialCount; ++k)
        {
            const auto f = lowest * Bell::ratios[k] * (1.0 + bellBend);
            // Higher partials die sooner, as they do in anything solid.
            const auto lasts = now[toRing] * std::pow (1.0 + f / 400.0, -2.0 * Bell::fall) * (1.0 - now[toDamp]) + 0.06;
            const auto keep = f < 9000.0 ? std::pow (10.0, -3.0 / (lasts * rate)) : 0.0;
            for (std::size_t p = 0; p < 2; ++p)
            {
                const auto w = twoPi * (f + (p == 1 ? std::min (now[toBeat], 0.03 * f) : 0.0)) / rate;
                bellCos[2 * k + p] = keep * std::cos (w);
                bellSin[2 * k + p] = keep * std::sin (w);
            }
            // Where it is heard from, and how much of the blow each takes.
            const auto heard = 0.35 + 0.65 * std::abs (std::sin (pi * static_cast<double> (k + 1) * place));
            bellLeft[k] = heard * (k % 2 == 1 ? 0.75 : 1.0);
            bellRight[k] = heard * (k % 2 == 1 ? 1.0 : 0.75);
            bellTakes[k] = 1.5 / Bell::gain * std::sqrt (std::max (0.0, 1.0 - keep * keep));
        }
    }

    // The next sample of the bell, and how far the drone gives way to it.
    void ringBell (double& ringLeft, double& ringRight) noexcept
    {
        auto force = 0.0;
        if (blowAt < blowLong)
        {
            const auto x = static_cast<double> (blowAt++) / static_cast<double> (blowLong);
            force = blowForce * (std::sin (twoPi * x) + Bell::grit * noise() * std::sin (pi * x)) * 9.0 / static_cast<double> (blowLong);
        }
        else
            duckTo *= duckBack;
        ducked += (duckTo - ducked) * duckIn;
        ringLeft = ringRight = 0.0;
        for (std::size_t k = 0; k < partialCount; ++k)
        {
            auto out = 0.0;
            for (std::size_t q = 2 * k; q < 2 * k + 2; ++q)
            {
                const auto real = bellRe[q] * bellCos[q] - bellIm[q] * bellSin[q] + force + speech.touches * bellTakes[k];
                bellIm[q] = bellRe[q] * bellSin[q] + bellIm[q] * bellCos[q];
                bellRe[q] = real;
                out += bellIm[q] * (q % 2 == 1 ? 0.45 : 1.0);
            }
            ringLeft += out * bellLeft[k] * Bell::gain;
            ringRight += out * bellRight[k] * Bell::gain;
        }
        bellLoud = std::max (std::abs (ringLeft), bellLoud * bellFades);
    }

    void ringTube (const Block& inputLeft, const Block& inputRight, const Controls& c) noexcept
    {
        const auto damp = now[toDamp];
        tuneBell (c);
        speech.set ({ 2.0 * length / soundSpeed, length, now[toRing], damp, strain, place, c.ends, c.voiceMix });
        const auto noteTurn = twoPi * pitch / rate;
        const auto strainTo = std::min (1.0, now[toStrain] + surge);
        const auto glide = 1.0 - std::exp (-1.0 / (0.02 * fast)), slow = 1.0 - std::exp (-1.0 / (0.05 * fast)), fade = std::exp (-1.0 / (0.0025 * fast));
        const auto nearEnd = c.ends >= 1 ? 1.0 : -1.0, farEnd = c.ends == 2 ? 1.0 : -1.0;   // a shut end sends the wave back as it is, an open one upside down
        const auto detune = twoPi * now[toBeat] / fast;
        const auto keep = std::pow (10.0, -3.0 * (2.0 * length / soundSpeed) / std::max (0.05, now[toRing])) * (1.0 - 0.65 * damp);
        const auto k = 0.15 * std::exp2 (8.0 * std::pow (std::max (0.0, strain), 0.8));
        const auto feedsItself = 1.0 + 2.2 * std::pow (unit ((strain - 0.7) / 0.3), 1.3) * (1.0 - damp);
        const auto lopsided = 0.45 * strain, rest = std::sin (lopsided), hard = 1.0 + 3.0 * strain;
        makeUp = 0.62 * std::pow (k, 0.62) / std::sqrt (feedsItself);
        // Evens out some of the difference between ringing in step and out of it: in step is still clearly louder.
        const auto evenTo = 0.42 / std::sqrt (0.12 + level);
        auto peak = 0.0;

        for (std::size_t i = 0; i < blockSize; ++i)
        {
            const auto in = 0.5 * (inputLeft[i] + inputRight[i]);
            for (std::size_t o = 0; o < over; ++o)
            {
                pitch += (now[toPitch] - pitch) * glide;
                length += (now[toLength] - length) * slow;
                strain += (strainTo - strain) * glide;
                place += (now[toPlace] - place) * slow;
                fold += (now[toFold] - fold) * glide;
                feed += (now[toTubeInput] - feed) * glide;
                drive += (now[toDrive] - drive) * glide;
                const auto turned1 = twoPi * pitch / fast;
                advance (phase1, turned1);
                advance (phase2, turned1 + detune);
                advance (phase3, turned1 * now[toInterval]);
                const auto a = std::sin (phase1), b = std::sin (phase2), d = std::sin (phase3);
                auto tonesLeft = a * 0.3 + b * 0.36 + d * 0.13, tonesRight = a * 0.3 + b * 0.24 + d * 0.24;   // at most 0.79
                if (fold > 0.001)
                {
                    if ((i & 7u) == 0 && o == 0)
                        deep = deepOf (fold);
                    const auto w = std::min (1.0, fold * 20.0);
                    tonesLeft += (0.72 * folded (tonesLeft * 1.266, deep) - tonesLeft) * w;
                    tonesRight += (0.72 * folded (tonesRight * 1.266, deep) - tonesRight) * w;
                }
                const auto m = micAt;
                toneLeft[m] = toneLeft[m + tapCount] = tonesLeft;
                toneRight[m] = toneRight[m + tapCount] = tonesRight;

                const auto between = o == 0 ? 0.5 * (lastIn + in) : in;
                const auto burst = hit > 1e-5 ? hit * (0.5 + 0.8 * noise()) : 0.0;
                hit *= fade;
                const auto into = (tonesLeft + tonesRight) * 0.367 * drive + between * feed + burst + noise() * 1e-6;

                // Round the tube. The wave reaching each end is dulled a little, then sent back. The near end is where the
                // tones come in and where it all folds.
                const auto one = length / soundSpeed * fast - lateness;
                dulled1 += (tapAt (rightLine, at, one) - dulled1) * dull;
                dulled0 += (tapAt (leftLine, at, one) - dulled0) * dull;
                const auto back = nearEnd * dulled0, steady = back - dcIn + still * dcOut;   // nothing stands still in the tube
                dcIn = back;
                dcOut = steady;
                rightLine[at] = keep * feedsItself * (std::sin (k * (steady + into * hard) + lopsided) - rest) / k;
                leftLine[at] = farEnd * dulled1;
                at = (at + 1) & lineMask;

                // Two ears, a little apart.
                const auto other = place > 0.5 ? place - 0.035 : place + 0.035;
                micLeft[m] = micLeft[m + tapCount] = tapAt (rightLine, at, place * one) + tapAt (leftLine, at, (1.0 - place) * one);
                micRight[m] = micRight[m + tapCount] = tapAt (rightLine, at, other * one) + tapAt (leftLine, at, (1.0 - other) * one);
                micAt = m + 1 == tapCount ? 0 : m + 1;
            }
            lastIn = in;

            auto wetLeft = 0.0, wetRight = 0.0, plainLeft = 0.0, plainRight = 0.0;
            for (std::size_t t = 0; t < tapCount; ++t)
            {
                wetLeft += taps[t] * micLeft[micAt + t];
                wetRight += taps[t] * micRight[micAt + t];
                plainLeft += taps[t] * toneLeft[micAt + t];
                plainRight += taps[t] * toneRight[micAt + t];
            }
            wetLeft *= makeUp;
            wetRight *= makeUp;
            peak = std::max ({ peak, std::abs (wetLeft), std::abs (wetRight) });
            even += (evenTo - even) * slowly;
            offLeft += (wetLeft - offLeft) * centring;
            offRight += (wetRight - offRight) * centring;
            wetLeft = (wetLeft - offLeft) * even;
            wetRight = (wetRight - offRight) * even;

            // Strike's bell, and the drone giving way to it.
            auto ringLeft = 0.0, ringRight = 0.0;
            ringBell (ringLeft, ringRight);
            const auto gives = 1.0 - ducked;
            wetLeft = wetLeft * gives + 0.8 * std::tanh (ringLeft);
            wetRight = wetRight * gives + 0.8 * std::tanh (ringRight);
            plainLeft *= gives;
            plainRight *= gives;

            // The voice, on three notes that go with the tones, and the drone giving way to it.
            const auto edge = 0.35 + 0.65 * std::min (1.0, fold * 1.5), soft = (1.0 - edge) * 0.5;
            const auto note1 = edge * brightNote (phase1, noteTurn) + soft * std::sin (phase1);
            const auto note2 = edge * brightNote (phase2, noteTurn) + soft * std::sin (phase2);
            const auto note3 = edge * brightNote (phase3, noteTurn * now[toInterval]) + soft * std::sin (phase3);
            speech.tick (in, feed, 0.2 * note1 + 0.07 * note2 + 0.15 * note3, 0.07 * note1 + 0.2 * note2 + 0.15 * note3);
            const auto yields = 1.0 - speech.duck;

            tones += (now[toTonesLevel] - tones) * easing;
            tube += (now[toTubeLevel] - tube) * easing;

            // Into Sift's frames, and out either what they made of the sound `size` samples ago or, round them, the sound
            // now. One crosses to the other in a quarter of a second.
            const auto nowLeft = (plainLeft * tones * 0.8 + wetLeft * tube) * yields + speech.left * tube;
            const auto nowRight = (plainRight * tones * 0.8 + wetRight * tube) * yields + speech.right * tube;
            sifted = std::clamp (sifted + (sifting ? 4.0 : -4.0) / rate, 0.0, 1.0);
            if (sifted >= 1.0 || sifted <= 0.0)
            {
                busLeft[i] = sifted >= 1.0 ? outLeft[busAt] : nowLeft;
                busRight[i] = sifted >= 1.0 ? outRight[busAt] : nowRight;
            }
            else
            {
                const auto late = std::sin (sifted * pi / 2.0), direct = std::cos (sifted * pi / 2.0);
                busLeft[i] = outLeft[busAt] * late + nowLeft * direct;
                busRight[i] = outRight[busAt] * late + nowRight * direct;
            }
            outLeft[busAt] = outRight[busAt] = 0.0;
            inLeft[busAt] = nowLeft;
            inRight[busAt] = nowRight;
            busAt = (busAt + 1) & (size - 1);
        }
        level += (peak - level) * ease (peak > level ? 0.04 : 0.15);
        usual += (level - usual) * ease (2.5);
    }

    static void advance (double& phase, double by) noexcept
    {
        phase += by;
        if (phase >= twoPi)
            phase -= twoPi;
    }

    void transform (bool back) noexcept
    {
        for (std::size_t i = 0; i < size; ++i)
            if (const auto j = reversed[i]; j > i)
            {
                std::swap (re[i], re[j]);
                std::swap (im[i], im[j]);
            }
        for (std::size_t half = 1; half < size; half *= 2)
        {
            const auto stride = size / 2 / half;
            for (std::size_t start = 0; start < size; start += 2 * half)
                for (std::size_t k = 0; k < half; ++k)
                {
                    const auto wr = cosine[k * stride], wi = back ? -sine[k * stride] : sine[k * stride];
                    const auto a = start + k, b = a + half;
                    const auto x = re[b] * wr - im[b] * wi, y = im[b] * wr + re[b] * wi;
                    re[b] = re[a] - x;
                    im[b] = im[a] - y;
                    re[a] += x;
                    im[a] += y;
                }
        }
    }

    // How loud a bin is. Higher ones are weighed 3 dB an octave up, or the lowest would always win.
    double weightOf (std::size_t k) const noexcept { return std::min (static_cast<double> (k), weighTo); }
    double loudOf (std::size_t k) const noexcept
    {
        const auto m = (size - k) & (size - 1);
        return (re[k] * re[k] + im[k] * im[k] + re[m] * re[m] + im[m] * im[m]) * weightOf (k);
    }

    // Sift: keeps the overtones within some way of the loudest one, so it works the same however loud it is. Left is the
    // real part and right the imaginary one: the same gain on a bin and its mirror does both sides alike, and the image
    // holds still.
    void siftFrame() noexcept
    {
        for (std::size_t i = 0; i < size; ++i)
        {
            const auto k = (busAt + i) & (size - 1);
            re[i] = inLeft[k] * window[i];
            im[i] = inRight[k] * window[i];
        }
        transform (false);
        auto highest = 1e-9;
        for (std::size_t k = 1; k < size / 2; ++k)
            highest = std::max (highest, loudOf (k));
        top = std::max (highest, top * topFalls);
        const auto sift = now[toSift], reach = 90.0 * std::pow (1.0 - sift, 1.4) + 2.0, on = unit (sift * 25.0);
        for (std::size_t k = 0; k <= size / 2; ++k)
        {
            const auto under = 10.0 * std::log10 (loudOf (std::max (std::size_t { 1 }, k)) / top + 1e-14), x = unit ((under + reach) / 6.0 + 0.5);
            gain[k] += (1.0 - on + on * x * x * (3.0 - 2.0 * x) - gain[k]) * siftStep;
        }

        // The page's bars, and where the middle of the sound is, in octaves, for the grid.
        auto weight = 1e-9, sum = 0.0;
        for (std::size_t b = 0; b < barCount; ++b)
        {
            auto best = 0.0, open = 0.0;
            const auto last = std::min (size / 2, std::max (edges[b], edges[b + 1] - 1));
            for (auto k = std::min (size / 2, edges[b]); k <= last; ++k)
                if (const auto v = loudOf (k) / weightOf (k); v >= best)
                {
                    best = v;
                    open = gain[k];
                }
            pictures.bars[b] = 10.0 * std::log10 (best * 4.0 / static_cast<double> (size) / static_cast<double> (size) + 1e-10);
            pictures.open[b] = open;
            const auto w = std::pow (10.0, pictures.bars[b] / 20.0) * open;
            weight += w;
            sum += w * static_cast<double> (b);
        }
        middle = sum / weight * std::log2 (400.0) / static_cast<double> (barCount);

        for (std::size_t k = 0; k <= size / 2; ++k)
        {
            const auto m = (size - k) & (size - 1);
            re[k] *= gain[k];
            im[k] *= gain[k];
            if (m != k)
            {
                re[m] *= gain[k];
                im[m] *= gain[k];
            }
        }
        transform (true);
        constexpr auto back = 1.0 / (1.5 * static_cast<double> (size));
        for (std::size_t i = 0; i < size; ++i)
        {
            const auto k = (busAt + i) & (size - 1);
            outLeft[k] += re[i] * window[i] * back;
            outRight[k] += im[i] * window[i] * back;
        }
    }

    // The room, the volume and the ceiling. There are two rooms, so that a change crosses over in half a second. The next
    // change waits for it. The old room listens on for 10 seconds, and for as long as the grid moves Room, so going back
    // to it finds it full. Then it hears nothing for longer than any of them rings, so what was in it dies away and never comes
    // back later, and then it rests: some rooms are more work than all the rest together.
    void finish (Block& left, Block& right, const Controls& c) noexcept
    {
        if (roomTypes[0] < 0)
            for (std::size_t i = 0; i < rooms.size(); ++i)
                setRoom (i, room);
        if (roomFade >= 1.0 && room != roomTypes[roomIn])
        {
            roomIn = 1 - roomIn;
            setRoom (roomIn, room);
            roomFade = 0.0;
        }
        if (roomFade < 1.0 || roomPushed)
        {
            listening = listenFor;
            emptying = emptyIn;
        }
        const auto much = now[toSpaceLevel] * 1.2, volumeTo = c.volumeDb <= -59.9 ? 0.0 : std::pow (10.0, c.volumeDb / 20.0);
        auto sum = 0.0;
        for (std::size_t i = 0; i < blockSize; ++i)
        {
            const rumination::Frame in { static_cast<float> (busLeft[i]), static_cast<float> (busRight[i]) };
            const auto comes = rooms[roomIn].tick (in);
            rumination::Frame goes {};
            if (listening > 0)
            {
                --listening;
                goes = rooms[1 - roomIn].tick (in);
            }
            else if (emptying > 0)
            {
                --emptying;
                rooms[1 - roomIn].tick ({});
            }
            roomFade = std::min (1.0, roomFade + 2.0 / rate);
            // The first 0.15 s is silent, for the new one to settle in.
            const auto x = std::max (0.0, (roomFade - 0.3) / 0.7), a = std::sin (x * pi / 2.0), b = x < 1.0 ? std::cos (x * pi / 2.0) : 0.0;
            volume += (volumeTo - volume) * easing;
            wet += (much - wet) * easing;
            left[i] = ceiling ((busLeft[i] + (static_cast<double> (comes.left) * a + static_cast<double> (goes.left) * b) * wet) * volume);
            right[i] = ceiling ((busRight[i] + (static_cast<double> (comes.right) * a + static_cast<double> (goes.right) * b) * wet) * volume);
            sum += left[i] * left[i] + right[i] * right[i];
        }
        // As a VU meter hears it, averaged over 0.3 s.
        power += (sum / static_cast<double> (2 * blockSize) - power) * ease (0.15);
    }

    void setRoom (std::size_t which, int type) noexcept
    {
        roomTypes[which] = type;
        rumination::Reverb::Settings settings;
        settings.type = type + 1;
        rooms[which].set (settings);
    }

    static double ceiling (double x) noexcept
    {
        const auto a = std::abs (x);
        return a <= 0.7 ? x : std::copysign (0.7 + 0.28 * std::tanh ((a - 0.7) / 0.28), x);
    }

    // The picture of the tube: the wave at each place now, and the most it has swung there lately. And the tones'.
    void draw() noexcept
    {
        const auto one = length / soundSpeed * fast;
        for (std::size_t p = 0; p < points; ++p)
        {
            const auto x = static_cast<double> (p) / static_cast<double> (points - 1);
            const auto here = (tapAt (rightLine, at, x * one) + tapAt (leftLine, at, (1.0 - x) * one)) * makeUp;
            pictures.shape[p] = here;
            pictures.swing[p] = std::max (std::abs (here) + 0.8 * std::tanh (bellLoud) * std::sin (pi * x), pictures.swing[p] * rests);
        }
        if (++sincePicture < 6)
            return;
        sincePicture = 0;
        const auto times = now[toInterval], second = phase2 - phase1, third = phase3 - phase1 * times, depth = deepOf (fold), w = std::min (1.0, fold * 20.0);
        for (std::size_t i = 0; i < wavePoints; ++i)
        {
            const auto t = 4.0 * pi * static_cast<double> (i) / static_cast<double> (wavePoints - 1);
            const auto x = (0.3 * std::sin (t) + 0.3 * std::sin (t + second) + 0.185 * std::sin (t * times + third)) * 1.266;
            pictures.wave[i] = x + (0.91 * folded (x, depth) - x) * w;
        }
    }

    double rate = 48000.0, fast = 96000.0, per48 = 1.0;
    double dull = 0.76, lateness = 0.3, still = 0.9998, slowly = 0.0005, centring = 0.001, easing = 0.002, rests = 0.985, siftStep = 0.35, topFalls = 0.9;
    bool started = false;
    std::uint32_t random = 20261224u;

    // The tones and the tube, each control easing to where it has been moved.
    std::array<double, tapCount> taps {};
    double phase1 = 0.0, phase2 = 1.3, phase3 = 2.1;
    double pitch = 82.4, length = 4.16, strain = 0.3, place = 0.21, fold = 0.0, feed = 0.0, drive = 0.0, deep = 0.25;
    Line rightLine, leftLine;
    std::size_t at = 0, micAt = 0;
    double dulled0 = 0.0, dulled1 = 0.0, dcIn = 0.0, dcOut = 0.0, lastIn = 0.0, hit = 0.0, makeUp = 1.0;
    bool wasPressed = false;
    Mic micLeft {}, micRight {}, toneLeft {}, toneRight {};
    double even = 0.5, offLeft = 0.0, offRight = 0.0, tones = 0.0, tube = 0.0, level = 0.0, usual = 0.0;

    // Strike's bell. blown is a hit waiting to be rung, and how hard.
    static constexpr std::size_t partialCount = Bell::ratios.size();
    std::array<double, 2 * partialCount> bellRe {}, bellIm {}, bellCos {}, bellSin {};
    std::array<double, partialCount> bellLeft {}, bellRight {}, bellTakes {};
    double blown = 0.0, blowForce = 0.0, bellBend = 0.0, surge = 0.0, ducked = 0.0, duckTo = 0.0, bellLoud = 0.0;
    double duckIn = 0.005, duckBack = 0.99995, bellFades = 0.9998;
    int blowAt = 0, blowLong = 0;

    // The grid.
    std::array<double, targetCount> now {}, shownPlaces {};   // the controls as the grid has moved them, and in their dials' own travel
    std::array<double, sourceCount> sent {};
    std::array<double, columnCount> columns {}, stepOf {};
    std::array<Line, sourceCount> behind;
    std::size_t behindAt = 0;
    rumination::Lorenz chaos;
    std::array<double, 3> chaosNow {};
    rumination::Onset onset;
    Voice speech;
    double voice = 0.0, low = 0.0, hissing = 0.0, body = 0.0, middle = 0.0, usualMiddle = 0.0;
    bool knowsMiddle = false, ready = true;
    double turnedAt = 0.0, flash = 0.0, beatWas = 0.0, turn = 0.0, step = 0.4, stepShown = 0.4;
    unsigned memory = 0b10110100u;

    // Sift, and the room after it.
    Line inLeft, inRight, outLeft, outRight, re, im, window, cosine, sine, gain;
    std::vector<std::size_t> reversed;
    std::array<std::size_t, barCount + 1> edges {};
    std::size_t busAt = 0, since = 0;
    double top = 0.0, weighTo = 400.0, sifted = 0.0;   // sifted: how much of what is heard has been through it
    bool sifting = false, chose = false;
    Block busLeft {}, busRight {};
    std::array<rumination::Reverb, 2> rooms;
    std::array<int, 2> roomTypes { -1, -1 };
    std::size_t roomIn = 0;
    // Samples the old room listens on for, and is then given to die away in, and how many are left of each. It starts listening.
    int listenFor = 480000, emptyIn = 1440000, listening = 480000, emptying = 1440000;
    bool roomPushed = false;   // the grid is moving Room
    int room = -1;
    double roomFade = 1.0, volume = 1.0, wet = 0.0, power = 0.0;
    int sincePicture = 0;
};
}
