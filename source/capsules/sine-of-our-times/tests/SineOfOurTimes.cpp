// Sine of Our Times' own tests: that it plays what the sketch plays (SketchTakes.h), that the host's buffer size changes
// nothing, that the grid, Coupling, Strike and the buttons do what they say, and that nothing blows up. Whether it sounds
// good is judged by ear. Run them with ./Tests "[capsule]".

#include "SketchTakes.h"
#include <Capsule.h>
#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <numbers>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace
{
using capsule::Controls, capsule::Sound;
using Input = std::function<double (double)>;   // the sound at a time in seconds
using Values = std::map<std::string, float>;

constexpr double rate = 48000.0;

double silence (double) { return 0.0; }
// A note twice a second.
double bursts (double t) { return std::fmod (t, 0.5) < 0.12 ? 0.4 * std::sin (2.0 * std::numbers::pi * 220.0 * t) : 0.0; }
// Something like a voice: syllables, with more than one overtone.
double talk (double t)
{
    const auto into = std::fmod (t, 0.6), turn = 2.0 * std::numbers::pi * t;
    return into < 0.38 ? std::sin (std::numbers::pi * into / 0.38) * (0.2 * std::sin (130.0 * turn) + 0.15 * std::sin (520.0 * turn) + 0.1 * std::sin (1700.0 * turn)) : 0.0;
}

struct Heard
{
    std::vector<double> left, right;
};

// struck: the Strike button held for a tenth of a second from 1 s.
Heard playSound (Controls controls, double seconds, const Input& input, bool struck = false)
{
    const auto sound = std::make_unique<Sound>();
    sound->prepare (rate, 0u);
    Heard heard;
    Sound::Block in {}, left {}, right {};
    const auto blocks = static_cast<std::size_t> (seconds * rate / static_cast<double> (capsule::blockSize));
    for (std::size_t b = 0; b < blocks; ++b)
    {
        for (std::size_t i = 0; i < capsule::blockSize; ++i)
            in[i] = input (static_cast<double> (b * capsule::blockSize + i) / rate);
        const auto time = static_cast<double> (b * capsule::blockSize) / rate;
        if (struck)
            controls.set[capsule::toStrike] = time >= 1.0 && time < 1.1 ? 1.0 : 0.0;
        sound->process (in, in, left, right, controls);
        heard.left.insert (heard.left.end(), left.begin(), left.end());
        heard.right.insert (heard.right.end(), right.begin(), right.end());
    }
    return heard;
}

double loudness (const std::vector<double>& x, std::size_t from, std::size_t count)
{
    auto sum = 0.0;
    for (std::size_t i = from; i < from + count; ++i)
        sum += x[i] * x[i];
    return std::sqrt (sum / static_cast<double> (count));
}

// The settings each of the sketch's takes was made with.
Controls controlsFor (const std::string& take)
{
    using namespace capsule;
    Controls c;
    c.set[toCoupling] = 0.0;
    if (take == "opens")
        c.set[toCoupling] = 0.5;
    else if (take == "folded")
    {
        c.set[toFold] = 0.5;
        c.set[toStrain] = 0.5;
        c.set[toLength] = 3.0;
        c.set[toInterval] = 2.0;
    }
    else if (take == "strained")
    {
        c.set[toStrain] = 0.9;
        c.set[toRing] = 10.0;
        c.set[toPlace] = 0.7;
        c.ends = 1;
    }
    else if (take == "sifted")
    {
        c.set[toSift] = 0.6;
        c.set[toStrain] = 0.6;
        c.set[toPitch] = 110.0;
    }
    else if (take == "example")
    {
        c.set[toCoupling] = 0.5;
        c.set[toRate] = 4.0;
        c.sends = { { { 0.0, 0.0, 0.0, 0.5, 0.0 }, { 0.25, 0.0, 0.0, 0.0, 0.5 }, { 0.0, 0.0, 0.45, 0.0, 0.3 }, { 0.0, 0.0, 0.3, 0.5, 0.0 } } };
    }
    else if (take == "phased")
    {
        c.set[toCoupling] = 0.6;
        c.set[toBeat] = 2.0;
        c.set[toRate] = 6.0;
        c.sources = { fromBeating, fromBeating, fromMemory, fromMemory };
        c.sends[1][1] = 0.6;
        c.sends[3][0] = 0.5;
    }
    else if (take == "played")
    {
        c.set[toCoupling] = 0.7;
        c.set[toDrive] = 0.2;
        c.set[toRoom] = 4.0;
        c.clock = 2;
        c.sources = { fromLoudness, fromBrightness, fromMemory, fromDrift };
        c.targets[0] = toStrike;
        c.sends[0][0] = 1.0;
        c.sends[1][3] = 0.5;
    }
    else if (take == "struck")
    {
        c.set[toRing] = 6.0;
        c.set[toBeat] = 2.0;
        c.set[toLength] = 3.0;
    }
    else if (take == "spoken")
    {
        c.set[toRing] = 6.0;
        c.set[toStrain] = 0.5;
        c.set[toLength] = 3.0;
        c.set[toInterval] = 2.0;
        c.set[toBeat] = 2.0;
        c.set[toFold] = 0.2;
        c.voiceMix = 0.9;
    }
    else if (take == "sung")
    {
        c.set[toCoupling] = 0.6;
        c.set[toRing] = 14.0;
        c.set[toSift] = 0.2;
        c.set[toPlace] = 0.6;
        c.ends = 1;
        c.voiceMix = 0.6;
        c.sends[3][2] = 0.8;
        c.sends[0][0] = 0.4;
    }
    else if (take == "roomy")
    {
        c.set[toCoupling] = 1.0;
        c.set[toRate] = 3.0;
        c.set[toSpaceLevel] = 0.8;
        c.sources = { fromDrift, fromTube, fromMemory, fromDrift };
        c.targets[4] = toRoom;
        c.targets[3] = toDamp;
        c.sends[2][4] = 1.0;
        c.sends[0][3] = 0.6;
    }
    else
        FAIL ("no settings for " << take);
    return c;
}

float startOf (const params::FloatParameter& p) { return p.defaultValue; }
float startOf (const params::SteppedParameter& p) { return static_cast<float> (p.defaultIndex); }
float startOf (const params::BoolParameter& p) { return p.defaultValue ? 1.0f : 0.0f; }

capsule::Settings settingsFrom (const Values& changed)
{
    const auto get = [&] (const auto& p) -> float {
        if (const auto found = changed.find (p.id); found != changed.end())
            return found->second;
        return startOf (p);
    };
    return capsule::Capsule::read (get);
}

// The plugin around the capsule: its parameters, which the capsule's own moves change after each block.
struct Rig
{
    std::unique_ptr<capsule::Capsule> capsule = std::make_unique<capsule::Capsule> (1u);   // a fixed seed: the same every run
    Values values;
    double time = 0.0;

    explicit Rig (Values start = {}) : values (std::move (start)) { capsule->prepare (rate, settingsFrom (values)); }

    std::vector<float> play (double seconds, std::size_t block = 64, const Input& input = silence)
    {
        std::vector<float> heard;
        std::vector<float> left (block), right (block);
        const auto count = static_cast<std::size_t> (seconds * rate);
        while (heard.size() < count)
        {
            const auto n = std::min (block, count - heard.size());
            for (std::size_t i = 0; i < n; ++i, time += 1.0 / rate)
                left[i] = right[i] = static_cast<float> (input (time));
            capsule->process (left.data(), right.data(), static_cast<int> (n), settingsFrom (values));
            capsule->takeMoves ([this] (const auto& p, float value) { values[p.id] = value; });
            heard.insert (heard.end(), left.begin(), left.begin() + static_cast<std::ptrdiff_t> (n));
        }
        return heard;
    }

    void press (const std::string& id)
    {
        values[id] = 1.0f;
        play (0.01);
        values[id] = 0.0f;
        play (0.01);
    }
};

double furthest (const std::vector<float>& a, const std::vector<float>& b)
{
    REQUIRE (a.size() == b.size());
    auto most = 0.0;
    for (std::size_t i = 0; i < a.size(); ++i)
        most = std::max (most, static_cast<double> (std::abs (a[i] - b[i])));
    return most;
}
}

TEST_CASE ("It plays what the sketch plays", "[capsule][sketch]")
{
    for (const auto& take : sketch::takes())
    {
        INFO (take.name);
        // Past 70% Strain the tube feeds itself, and the last digit of a sum decides what it does seconds later. The
        // sketch differs from itself as much (0.4 dB, with its lines kept in doubles), so only its loudness is held to.
        const auto wild = std::string (take.name) == "strained";
        const std::string name = take.name;
        const Input input = name == "played" ? Input (bursts) : name == "spoken" || name == "sung" ? Input (talk) : Input (silence);
        const auto heard = playSound (controlsFor (name), 4.0, input, name == "struck");

        auto worst = 0.0;
        for (std::size_t w = 0; w < take.loud.size() / 2; ++w)
            for (const auto& [side, k] : { std::pair { &heard.left, 2 * w }, std::pair { &heard.right, 2 * w + 1 } })
                if (const auto was = static_cast<double> (take.loud[k]); was > 1e-3)
                    worst = std::max (worst, std::abs (20.0 * std::log10 (std::max (1e-9, loudness (*side, w * 4800, 4800)) / was)));
        INFO ("loudness, at most " << worst << " dB away");
        CHECK (worst < (wild ? 1.5 : 0.1));

        auto early = 0.0, late = 0.0;
        for (std::size_t i = 0; i < take.early.size(); ++i)
        {
            early = std::max (early, std::abs (heard.left[24000 + i] - static_cast<double> (take.early[i])));
            late = std::max (late, std::abs (heard.left[144000 + i] - static_cast<double> (take.late[i])));
        }
        INFO ("samples, at most " << early << " away at 0.5 s and " << late << " at 3 s");
        CHECK (early < 5e-4);
        if (! wild)
            CHECK (late < 5e-4);
    }
}

TEST_CASE ("With Sift off the same sound comes 85 ms sooner", "[capsule]")
{
    // No room: it isn't the same from one moment to the next.
    Controls direct;
    direct.set[capsule::toSpaceLevel] = 0.0;
    auto through = direct;
    through.sends[0][4] = 1e-9;
    const auto soon = playSound (direct, 3.0, bursts), late = playSound (through, 3.0, bursts);
    auto most = 0.0, loudest = 0.0;
    for (std::size_t i = 48000; i + Sound::size < soon.left.size(); ++i)
    {
        most = std::max (most, std::abs (soon.left[i] - late.left[i + Sound::size]));
        loudest = std::max (loudest, std::abs (soon.left[i]));
    }
    CHECK (loudest > 0.05);
    CHECK (most < 1e-4);
}

TEST_CASE ("Strike is heard within 10 ms, and Sift comes and goes without a click", "[capsule]")
{
    Rig quiet ({ { "drive", 0.0f }, { "tones_level", 0.0f }, { "strain", 0.0f }, { "place", 2.0f } });
    quiet.play (1.0);
    quiet.values["strike"] = 1.0f;
    const auto struck = quiet.play (0.01);
    CHECK (*std::max_element (struck.begin(), struck.end()) > 0.005f);

    // The largest corner in the sound, against the same sound left alone.
    const auto sharpest = [] (const std::vector<float>& x) {
        auto most = 0.0f;
        for (std::size_t i = 2; i < x.size(); ++i)
            most = std::max (most, std::abs (x[i] - 2.0f * x[i - 1] + x[i - 2]));
        return most;
    };
    Rig still, moved;
    still.play (2.0);
    moved.play (2.0);
    const auto before = sharpest (still.play (2.0));
    moved.values["sift"] = 1.0f;
    const auto on = sharpest (moved.play (1.0));
    moved.values["sift"] = 0.0f;
    const auto off = sharpest (moved.play (1.0));
    INFO (before << " left alone, " << on << " as it comes in, " << off << " as it goes");
    CHECK (on < 2.0f * before);
    CHECK (off < 2.0f * before);
}

TEST_CASE ("The host's buffer size changes nothing", "[capsule]")
{
    const Values values { { "col1_row1", 40.0f }, { "col3_row3", 60.0f }, { "coupling", 80.0f } };
    Rig a (values), b (values);
    const auto small = a.play (2.0, 37, bursts), large = b.play (2.0, 1024, bursts);
    CHECK (furthest (small, large) < 1e-6);
    CHECK (*std::max_element (small.begin(), small.end()) > 0.05f);
}

TEST_CASE ("With Coupling at None the grid moves nothing, whatever is patched", "[capsule]")
{
    Values still { { "coupling", 0.0f } }, busy = still;
    for (const auto& column : capsule::sendKnobs)
        for (const auto* knob : column)
            busy[knob->id] = 100.0f;
    busy["row1_target"] = static_cast<float> (capsule::toCoupling);
    busy["row2_target"] = static_cast<float> (capsule::toStrike);
    Rig a (still), b (busy);
    CHECK (furthest (a.play (3.0), b.play (3.0)) < 1e-6);
}

TEST_CASE ("Two columns on one source are opposites", "[capsule]")
{
    const auto sound = std::make_unique<Sound>();
    sound->prepare (rate, 0u);
    Controls c;
    c.sources = { capsule::fromBeating, capsule::fromBeating, capsule::fromDrift, capsule::fromMemory };
    Sound::Block in {}, left {}, right {};
    auto most = 0.0;
    for (int i = 0; i < 2000; ++i)
    {
        sound->process (in, in, left, right, c);
        most = std::max (most, std::abs (sound->turned()[0] + sound->turned()[1]));
    }
    CHECK (most < 1e-9);
}

TEST_CASE ("Strike rings the tube, and the grid can hit it", "[capsule]")
{
    // Nothing else going in.
    const Values quiet { { "drive", 0.0f }, { "tones_level", 0.0f }, { "strain", 0.0f } };
    Rig rig (quiet);
    const auto peak = [] (const std::vector<float>& x) {
        auto most = 0.0f;
        for (const auto v : x)
            most = std::max (most, std::abs (v));
        return most;
    };
    CHECK (peak (rig.play (1.0)) < 0.001f);
    rig.press ("strike");
    CHECK (peak (rig.play (1.0)) > 0.02f);

    auto patched = quiet;
    patched["row1_target"] = static_cast<float> (capsule::toStrike);
    patched["col1_row1"] = 100.0f;   // the tones' beating
    patched["beat"] = 2.0f;
    patched["coupling"] = 100.0f;
    Rig beaten (patched);
    CHECK (peak (beaten.play (3.0)) > 0.02f);
}

TEST_CASE ("Strike stands clear of the drone, and Damp chokes it", "[capsule]")
{
    const Controls drone;
    const auto alone = playSound (drone, 3.0, silence), struck = playSound (drone, 3.0, silence, true);
    // The drone beats, so each is held to itself unstruck at the same moment.
    const auto over = [&] (std::size_t from) { return 20.0 * std::log10 (loudness (struck.left, from, 2400) / loudness (alone.left, from, 2400)); };
    CHECK (std::abs (over (40000)) < 0.01);
    CHECK (over (48000) > 3.0);

    auto ringing = drone;
    ringing.set[capsule::toDrive] = ringing.set[capsule::toTonesLevel] = ringing.set[capsule::toSpaceLevel] = 0.0;
    auto damped = ringing;
    damped.set[capsule::toDamp] = 1.0;
    const auto open = playSound (ringing, 3.0, silence, true), choked = playSound (damped, 3.0, silence, true);
    CHECK (loudness (choked.left, 72000, 4800) < 0.1 * loudness (open.left, 72000, 4800));
}

TEST_CASE ("A voice is heard over the drone, and every dial has a hand in it", "[capsule][voice]")
{
    const Controls drone;
    const auto alone = playSound (drone, 3.0, silence).left, spoken = playSound (drone, 3.0, talk).left;
    // How much a voice changes the sound, against how loud the drone is, while there is one.
    const auto change = [] (const std::vector<double>& a, const std::vector<double>& b) {
        std::vector<double> apart (a.size());
        for (std::size_t i = 0; i < a.size(); ++i)
            apart[i] = a[i] - b[i];
        return loudness (apart, 60000, 14000) / loudness (b, 60000, 14000);   // from 1.25 s, a syllable's middle
    };
    CHECK (change (spoken, alone) > 0.5);

    // The drone off, so only the voice is left to change.
    auto quiet = drone;
    quiet.set[capsule::toDrive] = quiet.set[capsule::toTonesLevel] = quiet.set[capsule::toSpaceLevel] = 0.0;
    const auto plain = playSound (quiet, 3.0, talk).left;
    CHECK (loudness (plain, 60000, 14000) > 0.05);
    for (const auto& [dial, to] : { std::pair { capsule::toPitch, 140.0 }, std::pair { capsule::toInterval, 2.5 }, std::pair { capsule::toBeat, 6.0 },
                                    std::pair { capsule::toLength, 1.5 }, std::pair { capsule::toPlace, 0.5 }, std::pair { capsule::toRing, 15.0 },
                                    std::pair { capsule::toStrain, 0.8 } })
    {
        INFO (dial);
        auto turned = quiet;
        turned.set[dial] = to;
        CHECK (change (playSound (turned, 3.0, talk).left, plain) > 0.15);
    }
}

TEST_CASE ("Voice at 0 is the voice as it came, and does nothing with nothing coming in", "[capsule][voice]")
{
    Controls quiet;
    quiet.set[capsule::toDrive] = quiet.set[capsule::toTonesLevel] = quiet.set[capsule::toSpaceLevel] = 0.0;
    quiet.voiceMix = 0.0;
    const auto heard = playSound (quiet, 3.0, talk).left;
    // Alike, wherever it is loud: the most a delayed copy of what went in agrees with what came out.
    auto best = 0.0;
    for (std::size_t late = 0; late < 64; ++late)
    {
        auto both = 0.0, in = 0.0, out = 0.0;
        for (std::size_t i = 60000; i < 74000; ++i)
        {
            const auto was = talk (static_cast<double> (i - late) / rate);
            both += was * heard[i];
            in += was * was;
            out += heard[i] * heard[i];
        }
        best = std::max (best, both / std::sqrt (in * out));
    }
    CHECK (best > 0.8);

    Controls none, all;
    none.voiceMix = 0.0;
    all.voiceMix = 1.0;
    const auto a = playSound (none, 2.0, silence).left, b = playSound (all, 2.0, silence).left;
    auto most = 0.0;
    for (std::size_t i = 0; i < a.size(); ++i)
        most = std::max (most, std::abs (a[i] - b[i]));
    CHECK (most < 1e-9);
}

TEST_CASE ("The grid's buttons work with the window closed", "[capsule]")
{
    Rig rig;
    rig.press ("web_example");
    for (std::size_t column = 0; column < capsule::columnCount; ++column)
        for (std::size_t row = 0; row < capsule::rowCount; ++row)
            CHECK (std::abs (rig.values[capsule::sendKnobs[column][row]->id] - capsule::example[column][row]) < 1e-6f);

    rig.press ("col1_patch");
    CHECK (std::lround (rig.values["col1_source"]) == static_cast<long> (capsule::fromTube));
    rig.values["row1_target"] = static_cast<float> (capsule::toDamp);
    rig.values["coupling"] = 90.0f;

    rig.press ("web_reset");
    for (const auto& column : capsule::sendKnobs)
        for (const auto* knob : column)
            CHECK (std::abs (rig.values[knob->id]) < 1e-6f);
    CHECK (std::lround (rig.values["col1_source"]) == static_cast<long> (capsule::fromBeating));
    CHECK (std::lround (rig.values["row1_target"]) == static_cast<long> (capsule::toPitch));
    CHECK (std::abs (rig.values["coupling"] - 50.0f) < 1e-6f);
}

TEST_CASE ("A column's button goes round all the sources", "[capsule]")
{
    Rig rig;
    for (std::size_t i = 0; i < capsule::sourceCount; ++i)
        rig.press ("col2_patch");
    CHECK (std::lround (rig.values["col2_source"]) == static_cast<long> (capsule::param::col2Source.defaultIndex));
}

TEST_CASE ("The grid's targets and sources are in the sound's order", "[capsule]")
{
    CHECK (std::string (capsule::param::row1Target.labels[capsule::toDamp]) == "Damp");
    CHECK (std::string (capsule::param::row1Target.labels[capsule::toSift]) == "Sift");
    CHECK (std::string (capsule::param::row1Target.labels[capsule::toRoom]) == "Room");
    CHECK (std::string (capsule::param::col1Source.labels[capsule::fromBrightness]) == "Input Bright");
    CHECK (capsule::param::row1Target.count == static_cast<int> (capsule::targetCount));
    CHECK (capsule::param::col1Source.count == static_cast<int> (capsule::sourceCount));
    // A control's own range is where the grid thinks it is.
    const auto settings = settingsFrom ({});
    for (std::size_t i = 0; i < capsule::targetCount; ++i)
    {
        INFO (i);
        CHECK (std::abs (settings.controls.set[i] - Controls {}.set[i]) < 1e-5);
    }
}

TEST_CASE ("It carries on when the host prepares it again", "[capsule]")
{
    Rig a, b;
    a.play (2.0);
    b.play (2.0);
    b.capsule->prepare (rate, settingsFrom (b.values));
    CHECK (furthest (a.play (1.0), b.play (1.0)) < 1e-6);
}

TEST_CASE ("Volume all the way down is silent", "[capsule]")
{
    Rig rig ({ { "volume", -60.0f } });
    rig.play (1.0);
    for (const auto v : rig.play (0.5))
        REQUIRE (std::abs (v) < 1e-5f);
}

namespace
{
// The sound on its own, with what is set changed as it goes: each stretch is some seconds in one room with one input.
struct Stretch
{
    double seconds;
    int room;
    Input input;
};
std::vector<double> through (Controls controls, const std::vector<Stretch>& stretches)
{
    const auto sound = std::make_unique<Sound>();
    sound->prepare (rate, 0u);
    std::vector<double> heard;
    Sound::Block in {}, left {}, right {};
    auto time = 0.0;
    for (const auto& s : stretches)
    {
        controls.set[capsule::toRoom] = static_cast<double> (s.room);
        for (int b = 0; b < static_cast<int> (s.seconds * rate / static_cast<double> (capsule::blockSize)); ++b)
        {
            for (auto& sample : in)
            {
                sample = s.input (time);
                time += 1.0 / rate;
            }
            sound->process (in, in, left, right, controls);
            heard.insert (heard.end(), left.begin(), left.end());
        }
    }
    return heard;
}
}

TEST_CASE ("Back in a room left long ago, nothing of what was played in it then is heard", "[capsule][room]")
{
    // No drone, only what comes in, so the end should be silence. Space rings longest, for 18 s.
    Controls c;
    c.set[capsule::toCoupling] = c.set[capsule::toDrive] = c.set[capsule::toTonesLevel] = 0.0;
    c.set[capsule::toRing] = 0.5;
    c.set[capsule::toSpaceLevel] = 1.0;
    for (const auto old : { 6, 2, 4 })
    {
        INFO ("room " << old);
        const auto heard = through (c, { { 3.0, old, bursts }, { 33.0, old == 2 ? 3 : 0, silence }, { 3.0, old, silence } });
        const auto third = static_cast<std::size_t> (3.0 * rate) - 2 * capsule::blockSize;
        CHECK (loudness (heard, third / 2, third / 2) > 0.01);
        CHECK (loudness (heard, heard.size() - third, third) < 1e-5);
    }
}

TEST_CASE ("The room changes without a click, there and back, and as loud as if it had always been there", "[capsule][room]")
{
    Controls c;
    c.set[capsule::toSpaceLevel] = 1.0;
    c.set[capsule::toCoupling] = 0.0;
    const auto sharpest = [] (const std::vector<double>& x, double from, double to) {
        auto most = 0.0;
        for (auto i = static_cast<std::size_t> (from * rate); i < static_cast<std::size_t> (to * rate); ++i)
            most = std::max (most, std::abs (x[i] - 2.0 * x[i - 1] + x[i - 2]));
        return most;
    };
    // To the Room and back soon, while the Hall is still dying away, and again once it rests.
    const auto still = through (c, { { 50.0, 2, silence } });
    const auto moved = through (c, { { 4.0, 2, silence }, { 2.0, 0, silence }, { 4.0, 2, silence }, { 34.0, 0, silence }, { 6.0, 2, silence } });
    const auto usual = sharpest (still, 3.0, 40.0);
    CHECK (sharpest (moved, 3.9, 11.0) < 1.5 * usual);
    CHECK (sharpest (moved, 43.9, 45.0) < 1.5 * usual);
    const auto last = static_cast<std::size_t> (2.0 * rate);
    const auto was = loudness (still, still.size() - 2 * last, last), now = loudness (moved, moved.size() - last, last);
    INFO (20.0 * std::log10 (now / was) << " dB from the Hall that never left");
    CHECK (std::abs (20.0 * std::log10 (now / was)) < 1.0);
}

TEST_CASE ("Nothing makes it blow up", "[capsule]")
{
    for (const auto at : { 44100.0, 48000.0, 96000.0, 192000.0 })
    {
        INFO (at);
        capsule::Capsule plugin (7u);
        std::mt19937 random (11);
        std::uniform_real_distribution<float> any (0.0f, 1.0f);
        Values values;
        plugin.prepare (at, settingsFrom (values));
        std::vector<float> left (256), right (256);
        for (int block = 0; block < static_cast<int> (4.0 * at / 256.0); ++block)
        {
            if (block % 20 == 0)
            {
                for (const auto* p : capsule::param::floats)
                    values[p->id] = any (random) < 0.3f ? p->maximum : p->minimum + any (random) * (p->maximum - p->minimum);
                for (const auto* p : capsule::param::stepped)
                    values[p->id] = std::floor (any (random) * static_cast<float> (p->count) * 0.999f);
                values["strike"] = any (random) < 0.5f ? 1.0f : 0.0f;
                values["damp"] = any (random) < 0.2f ? 1.0f : 0.0f;
            }
            for (std::size_t i = 0; i < left.size(); ++i)
            {
                left[i] = 2.0f * any (random) - 1.0f;
                right[i] = 2.0f * any (random) - 1.0f;
            }
            plugin.process (left.data(), right.data(), static_cast<int> (left.size()), settingsFrom (values));
            auto sane = true;
            auto most = 0.0f;
            for (std::size_t i = 0; i < left.size(); ++i)
            {
                sane = sane && rumination::isSane (static_cast<double> (left[i])) && rumination::isSane (static_cast<double> (right[i]));
                most = std::max ({ most, std::abs (left[i]), std::abs (right[i]) });
            }
            REQUIRE (sane);
            REQUIRE (most < 1.0f);
        }
    }
}
