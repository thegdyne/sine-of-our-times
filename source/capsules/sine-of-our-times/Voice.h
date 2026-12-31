#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <vector>

// The voice, or whatever comes in: the drone says it. The tube the drone is in has no room for it, so it is said on three
// notes of its own, by splitting both into bands and making each band of the notes as loud as that band of the voice. The
// drone gives way while it lasts (duck). Every dial has a hand in it:
//   Pitch, Interval, Beat  the three notes it is said on, the first left, the second right
//   Fold                   how bright those are
//   Length                 the size of the throat: shorter moves the vowels up, longer down; and the tube it then rings
//   Listen                 where along that tube it is heard, which hollows it out in different places
//   Ring                   how long each sound hangs on after it is said, from clipped to a held chord, and how long the tube rings
//   Strain                 breaks it up
//   Damp                   clips it short
namespace capsule
{
class Voice
{
public:
    // Where the dials are, once a block. Lengths of time in seconds.
    struct Settings
    {
        double roundTrip = 0.024;   // of the tube, there and back
        double length = 4.16;       // of the tube, in metres
        double ring = 4.0, damp = 0.0, strain = 0.3, place = 0.21;
        int ends = 0;
        double mix = 0.75;          // 0 as it came in, 1 all of it said by the drone
    };

    void prepare (double newRate)
    {
        rate = newRate;
        for (std::size_t b = 0; b < bandCount; ++b)
        {
            const auto f = 110.0 * std::pow (75.0, static_cast<double> (b) / static_cast<double> (bandCount - 1));
            const auto w = 2.0 * std::numbers::pi * std::min (f, 0.45 * rate) / rate, alpha = std::sin (w) / (2.0 * 4.6), a0 = 1.0 + alpha;
            filters[b] = { alpha / a0, -2.0 * std::cos (w) / a0, (1.0 - alpha) / a0 };
            hisses[b] = std::clamp ((f - 1800.0) / 3000.0, 0.0, 1.0);
        }
        line.assign (lineSize, 0.0);
        up = over (0.004);
        slow = over (0.03);
        quick = over (0.003);
        lets = over (0.25);
        dulls = 1.0 - std::pow (1.0 - 0.55, 48000.0 / rate);
        cuts = std::pow (0.99, 48000.0 / rate);
    }

    void set (const Settings& s) noexcept
    {
        round = s.roundTrip * rate;
        const auto keep = std::pow (10.0, -3.0 * s.roundTrip / (0.04 + 0.05 * std::pow (s.ring, 1.4))) * (1.0 - 0.65 * s.damp);
        returns = s.ends == 1 ? -keep : keep;
        farEnd = s.ends == 2 ? 1.0 : -1.0;
        sings = 0.75 * std::sqrt (std::max (0.0, 1.0 - keep * keep));
        rough = std::clamp (s.strain * 1.2 - 0.2, 0.0, 1.0);
        bite = 1.0 + 7.0 * s.strain;
        nearer = s.place;
        other = nearer > 0.5 ? nearer - 0.035 : nearer + 0.035;
        said = std::sin (s.mix * std::numbers::pi / 2.0);
        plainly = std::cos (s.mix * std::numbers::pi / 2.0);
        throat = std::clamp (bandsAnOctave * 0.75 * std::log2 (4.16 / s.length), -4.5, 4.5);
        hangs = over ((0.018 + 0.0011 * std::pow (s.ring, 2.2)) * (1.0 - 0.9 * s.damp));
    }

    // One sample: what came in, how much of it is wanted, and the notes to say it on.
    void tick (double in, double feed, double noteLeft, double noteRight) noexcept
    {
        // No rumble, and quiet voices are brought up, loud ones held.
        const auto cut = in - cutIn + cuts * cutOut;
        cutIn = in;
        cutOut = cut;
        const auto now = std::abs (cut);
        level += (now - level) * (now > level ? quick : slow * 0.25);
        const auto wanted = level < 0.0012 ? 0.0 : std::min (14.0, std::pow (0.3 / (level + 0.004), 0.8));
        gain += (wanted - gain) * (wanted > gain ? slow * 0.3 : quick);
        const auto plain = cut * gain * feed;

        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        const auto hiss = static_cast<double> (static_cast<std::int32_t> (seed)) / 2147483648.0 * 0.14;
        for (std::size_t b = 0; b < bandCount; ++b)
        {
            const auto v = std::abs (inBand[b].tick (filters[b], plain));
            loud[b] += (v - loud[b]) * (v > loud[b] ? up : hangs);
        }
        auto sumLeft = 0.0, sumRight = 0.0, all = 0.0;
        for (std::size_t b = 0; b < bandCount; ++b)
        {
            const auto l = leftBand[b].tick (filters[b], noteLeft + hiss * hisses[b]), r = rightBand[b].tick (filters[b], noteRight - hiss * hisses[b]);
            under[b] += (0.5 * (std::abs (l) + std::abs (r)) - under[b]) * slow;
            // The voice's own band, moved by the size of the throat.
            const auto from = static_cast<double> (b) - throat, whole = std::floor (from);
            const auto i = static_cast<int> (whole);
            const auto a = loudAt (i), v = a + (loudAt (i + 1) - a) * (from - whole);
            // With nobody speaking there is nothing to say: more than 120 dB down, and the power is the slow part.
            if (v < 1e-9)
                continue;
            const auto g = v / (std::pow (under[b], 0.8) * 0.5 + 0.0006);
            sumLeft += l * g;
            sumRight += r * g;
            all += v;
        }
        auto l = roughened (1.25 * sumLeft), r = roughened (1.25 * sumRight);

        // Through a tube of its own.
        dull += (read (round) - dull) * dulls;
        const auto middle = 0.5 * (l + r);
        line[at] = middle + returns * dull;
        at = (at + 1) & lineMask;
        l = 0.6 * l + sings * ear (nearer);
        r = 0.6 * r + sings * ear (other);

        // As loud whatever the dials are at: it learns how loud it comes out for how loud it went in, while there is a voice.
        heard += (0.5 * (std::abs (l) + std::abs (r)) - heard) * lets;
        meant += (std::abs (plain) - meant) * lets;
        if (meant > 0.004)
            fit += (std::clamp (2.7 * meant / (heard + 1e-5), 0.35, 6.0) - fit) * lets * 2.5;
        touches = 0.35 * middle * said;
        left = 0.85 * std::tanh (l * fit / 0.85) * said + 1.6 * plain * plainly;
        right = 0.85 * std::tanh (r * fit / 0.85) * said + 1.6 * plain * plainly;

        const auto to = std::min (1.0, all * 2.5) * 0.75;
        duck += (to - duck) * (to > duck ? slow : lets);
    }

    double left = 0.0, right = 0.0;
    double duck = 0.0;      // how far the drone gives way
    double touches = 0.0;   // what of it strikes the bell

private:
    static constexpr std::size_t bandCount = 22, lineSize = 16384, lineMask = lineSize - 1;
    static constexpr double bandsAnOctave = 3.37;

    struct Filter
    {
        double b0 = 0.0, a1 = 0.0, a2 = 0.0;
    };
    // One band-pass, twice over.
    struct Band
    {
        double x1 = 0.0, x2 = 0.0, y1 = 0.0, y2 = 0.0, u1 = 0.0, u2 = 0.0, z1 = 0.0, z2 = 0.0;

        double tick (const Filter& k, double x) noexcept
        {
            const auto y = k.b0 * (x - x2) - k.a1 * y1 - k.a2 * y2;
            x2 = x1;
            x1 = x;
            y2 = y1;
            y1 = y;
            const auto z = k.b0 * (y - u2) - k.a1 * z1 - k.a2 * z2;
            u2 = u1;
            u1 = y;
            z2 = z1;
            z1 = z;
            return z;
        }
    };

    double over (double seconds) const noexcept { return 1.0 - std::exp (-1.0 / (seconds * rate)); }
    double loudAt (int band) const noexcept { return band >= 0 && band < static_cast<int> (bandCount) ? loud[static_cast<std::size_t> (band)] : 0.0; }
    double roughened (double x) const noexcept { return x + (std::sin (x * bite) / std::sqrt (bite) - x) * rough; }
    double read (double back) const noexcept
    {
        const auto from = static_cast<double> (at) - std::max (1.0, back) + static_cast<double> (lineSize);
        const auto i = static_cast<std::size_t> (from);
        const auto a = line[i & lineMask], b = line[(i + 1) & lineMask];
        return a + (b - a) * (from - static_cast<double> (i));
    }
    double ear (double along) const noexcept { return read (along * round / 2.0) + farEnd * read ((1.0 - along / 2.0) * round); }

    double rate = 48000.0;
    std::array<Filter, bandCount> filters {};
    std::array<double, bandCount> hisses {}, loud {}, under {};
    std::array<Band, bandCount> inBand {}, leftBand {}, rightBand {};
    std::vector<double> line;
    std::size_t at = 0;
    std::uint32_t seed = 7u;
    double cutIn = 0.0, cutOut = 0.0, level = 0.0, gain = 1.0, dull = 0.0, heard = 0.0, meant = 0.0, fit = 1.0;
    double up = 0.0, slow = 0.0, quick = 0.0, lets = 0.0, dulls = 0.55, cuts = 0.99;
    double round = 1164.0, returns = 0.0, farEnd = -1.0, sings = 0.0, rough = 0.0, bite = 1.0, nearer = 0.21, other = 0.245, said = 1.0, plainly = 0.0, throat = 0.0, hangs = 0.001;
};

// A bright note from a phase, 0 to 2 pi, and how far it turns in a sample, without the harshness of a bare ramp.
inline double brightNote (double phase, double turn) noexcept
{
    const auto t = phase / (2.0 * std::numbers::pi), d = turn / (2.0 * std::numbers::pi);
    const auto ramp = 2.0 * t - 1.0;
    if (t < d)
    {
        const auto x = t / d;
        return ramp - (x + x - x * x - 1.0);
    }
    if (t > 1.0 - d)
    {
        const auto x = (t - 1.0) / d;
        return ramp - (x * x + x + x + 1.0);
    }
    return ramp;
}
}
