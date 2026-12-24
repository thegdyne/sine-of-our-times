#pragma once

#include "../../library/rumination-lab/sound/Input.h"
#include "../../library/rumination-lab/sound/Seed.h"
#include "../../params/Resets.h"
#include "Parameters.h"
#include "Sound.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <tuple>
#include <type_traits>

// Sine of Our Times: a drone instrument. The library's input stage, then Sound.h: three tones and whatever comes in, through
// a tube of air, with a grid that lets seven sources move twenty controls. It sounds with nothing coming in. The page is
// ui/index.html, the sketch it came from handoff/sketch.html (v17).
//
// Sound.h works in blocks of 128 samples, whatever the host sends, so the host's buffer size doesn't change the sound.
//
// The Resets, Example and the columns' Next Source are done here, so they work from a controller with the window closed. A
// row's Patch needs the window open: it waits for the control the row should move, which is the page's to see.
namespace capsule
{
// The window's opening size, 0.72 of the page's panel, which scales itself to fit (Lab.fit).
inline constexpr int editorWidth = 1120;
inline constexpr int editorHeight = 703;

inline constexpr std::array<std::array<const params::FloatParameter*, rowCount>, columnCount> sendKnobs { {
    { &param::col1Row1, &param::col1Row2, &param::col1Row3, &param::col1Row4, &param::col1Row5 },
    { &param::col2Row1, &param::col2Row2, &param::col2Row3, &param::col2Row4, &param::col2Row5 },
    { &param::col3Row1, &param::col3Row2, &param::col3Row3, &param::col3Row4, &param::col3Row5 },
    { &param::col4Row1, &param::col4Row2, &param::col4Row3, &param::col4Row4, &param::col4Row5 }
} };
inline constexpr std::array<const params::SteppedParameter*, columnCount> sourceSwitches { &param::col1Source, &param::col2Source, &param::col3Source, &param::col4Source };
inline constexpr std::array<const params::SteppedParameter*, rowCount> targetSwitches { &param::row1Target, &param::row2Target, &param::row3Target, &param::row4Target, &param::row5Target };
inline constexpr std::array<const params::BoolParameter*, columnCount> nextSources { &param::col1Patch, &param::col2Patch, &param::col3Patch, &param::col4Patch };

// What the Example button sets the grid to, a row of it for each column. The page has the same.
inline constexpr std::array<std::array<float, rowCount>, columnCount> example { {
    { 0.0f, 0.0f, 0.0f, 50.0f, 0.0f }, { 25.0f, 0.0f, 0.0f, 0.0f, 50.0f }, { 0.0f, 0.0f, 45.0f, 0.0f, 30.0f }, { 0.0f, 0.0f, 30.0f, 50.0f, 0.0f }
} };

// The Reset buttons: the knobs each puts back to where they start, as on the page. Modulation's puts back what the grid is
// patched to as well (takeMoves).
namespace reset
{
inline constexpr std::array<const params::FloatParameter*, 4> tones { &param::pitch, &param::interval, &param::beat, &param::fold };
inline constexpr std::array<const params::FloatParameter*, 2> steps { &param::rate, &param::hold };
inline constexpr std::array<const params::FloatParameter*, 6> tube { &param::drive, &param::tubeInput, &param::length, &param::place, &param::ring, &param::strain };
inline constexpr std::array<const params::FloatParameter*, 4> heard { &param::sift, &param::tonesLevel, &param::tubeLevel, &param::spaceLevel };
inline constexpr std::array<const params::FloatParameter*, 21> web {
    &param::col1Row1, &param::col1Row2, &param::col1Row3, &param::col1Row4, &param::col1Row5, &param::col2Row1, &param::col2Row2,
    &param::col2Row3, &param::col2Row4, &param::col2Row5, &param::col3Row1, &param::col3Row2, &param::col3Row3, &param::col3Row4,
    &param::col3Row5, &param::col4Row1, &param::col4Row2, &param::col4Row3, &param::col4Row4, &param::col4Row5, &param::coupling
};
}
inline constexpr std::array resetButtons {
    params::Reset { &param::tonesReset, reset::tones, false }, params::Reset { &param::stepsReset, reset::steps, false },
    params::Reset { &param::tubeReset, reset::tube, false },   params::Reset { &param::heardReset, reset::heard, false },
    params::Reset { &param::webReset, reset::web, false }
};
inline constexpr params::Resets<resetButtons.size()> resetTable { resetButtons };

struct Settings
{
    Controls controls;
    double inputDb = 0.0;
    bool inputMuted = false;
    std::array<bool, columnCount> next {};
    bool webReset = false, webExample = false;
    params::Resets<resetButtons.size()>::Pressed resets {};
};

class Capsule
{
public:
    // Each copy of the plugin has its own seed, so two in a project don't drift together.
    Capsule() : Capsule (rumination::freshSeed()) {}
    explicit Capsule (std::uint32_t firstSeed) : seed (firstSeed), sound (std::make_unique<Sound>()) {}

    // Sift adds another Sound::size while it is in use. The host isn't told: it couldn't follow that while playing, and
    // it would make the plugin that late all the time.
    static constexpr int latencySamples = static_cast<int> (blockSize);
    // It never stops by itself. An hour, not infinity: release builds use fast maths, where infinity isn't safe to pass on.
    static constexpr double tailSeconds = 3600.0;
    // Only presses, and Fine, aren't saved.
    static constexpr auto notSaved = params::withResets (
        std::array { param::strike.id, param::damp.id, param::col1Patch.id, param::col2Patch.id, param::col3Patch.id, param::col4Patch.id,
                     param::row1Patch.id, param::row2Patch.id, param::row3Patch.id, param::row4Patch.id, param::row5Patch.id,
                     param::webExample.id, param::fine.id },
        resetButtons);
    static constexpr const params::BoolParameter* midiFine = &param::fine;

    template <typename Get>
    static Settings read (Get&& get) noexcept
    {
        const auto isOn = [&] (const auto& button) { return get (button) >= 0.5f; };
        const auto index = [&] (const params::SteppedParameter& choice) { return std::clamp (static_cast<int> (std::lround (get (choice))), 0, choice.count - 1); };
        const auto value = [&] (const params::FloatParameter& p) { return static_cast<double> (get (p)); };
        const auto part = [&] (const params::FloatParameter& p) { return static_cast<double> (get (p)) / 100.0; };

        Settings s;
        auto& c = s.controls;
        c.set = { value (param::pitch), value (param::interval), value (param::beat), part (param::fold), part (param::drive), part (param::tubeInput),
                  value (param::length), part (param::place), value (param::ring), part (param::strain), value (param::rate), part (param::hold),
                  part (param::sift), part (param::tonesLevel), part (param::tubeLevel), part (param::spaceLevel), part (param::coupling),
                  static_cast<double> (index (param::space)), isOn (param::strike) ? 1.0 : 0.0, isOn (param::damp) ? 1.0 : 0.0 };
        for (std::size_t column = 0; column < columnCount; ++column)
        {
            for (std::size_t row = 0; row < rowCount; ++row)
                c.sends[column][row] = part (*sendKnobs[column][row]);
            c.sources[column] = static_cast<std::size_t> (index (*sourceSwitches[column]));
            s.next[column] = isOn (*nextSources[column]);
        }
        for (std::size_t row = 0; row < rowCount; ++row)
            c.targets[row] = static_cast<std::size_t> (index (*targetSwitches[row]));
        c.ends = index (param::ends);
        c.clock = index (param::clock);
        c.volumeDb = value (param::volume);
        c.voiceMix = part (param::voiceMix);
        s.inputDb = value (param::inputLevel);
        s.inputMuted = isOn (param::inputMute);
        s.webReset = isOn (param::webReset);
        s.webExample = isOn (param::webExample);
        s.resets = resetTable.read (get);
        return s;
    }

    void prepare (double newRate, const Settings& settings)
    {
        input.prepare (newRate, settings.inputDb, settings.inputMuted);
        // Prepared again at the same rate (the host's buffer size changed, or it restarted the audio), it sounds on.
        if (! prepared || std::abs (newRate - rate) > 0.5)
        {
            rate = newRate;
            sound = std::make_unique<Sound>();
            sound->prepare (rate, seed);
            for (auto* block : { &inLeft, &inRight, &outLeft, &outRight })
                block->fill (0.0);
            filled = 0;
            untilShown = 0;
            prepared = true;
        }
        // A button held down now isn't a press, so opening a project moves nothing.
        resets.start (settings.resets);
        wasNext = settings.next;
        wasReset = settings.webReset;
        wasExample = settings.webExample;
    }

    // In place, stereo.
    void process (float* left, float* right, int samples, const Settings& settings) noexcept
    {
        input.set (settings.inputDb, settings.inputMuted);
        press (settings);
        auto peakLeft = 0.0f, peakRight = 0.0f;
        for (int i = 0; i < samples; ++i)
        {
            const auto in = input.tick ({ left[i], right[i] });
            inLeft[filled] = static_cast<double> (in.left);
            inRight[filled] = static_cast<double> (in.right);
            left[i] = static_cast<float> (outLeft[filled]);
            right[i] = static_cast<float> (outRight[filled]);
            peakLeft = std::max (peakLeft, std::abs (left[i]));
            peakRight = std::max (peakRight, std::abs (right[i]));
            if (++filled == blockSize)
            {
                filled = 0;
                sound->process (inLeft, inRight, outLeft, outRight, settings.controls);
                loudIn = std::max (loudIn, static_cast<float> (sound->sending()[fromLoudness]));
                if ((untilShown -= static_cast<int> (blockSize)) <= 0)
                {
                    untilShown += static_cast<int> (rate / 60.0);
                    show (settings.controls);
                }
            }
        }
        input.publish();
        raise (shownPeaks[0], peakLeft);
        raise (shownPeaks[1], peakRight);
    }

    // The knobs a Reset moves, the grid's pattern, and the columns' sources.
    template <typename Out>
    void takeMoves (Out&& out) noexcept
    {
        resets.moves (out);
        const auto patchBack = [&out] {
            for (const auto* choice : sourceSwitches)
                out (*choice, static_cast<float> (choice->defaultIndex));
            for (const auto* choice : targetSwitches)
                out (*choice, static_cast<float> (choice->defaultIndex));
        };
        if (resetPressed)
            patchBack();
        if (examplePressed)
        {
            patchBack();
            for (std::size_t column = 0; column < columnCount; ++column)
                for (std::size_t row = 0; row < rowCount; ++row)
                    out (*sendKnobs[column][row], example[column][row]);
            if (couplingLow)
                out (param::coupling, param::coupling.defaultValue);
        }
        resetPressed = examplePressed = false;
        for (std::size_t column = 0; column < columnCount; ++column)
            if (nextPressed[column])
            {
                nextPressed[column] = false;
                out (*sourceSwitches[column], static_cast<float> (nextSource[column]));
            }
    }

    // For the page, from the message thread.
    template <typename Out>
    void live (Out&& out)
    {
        const std::array peaks { shownPeaks[0].exchange (0.0f, std::memory_order_relaxed), shownPeaks[1].exchange (0.0f, std::memory_order_relaxed) };
        out ("out", peaks);
        out ("in", input.takePeaks());
        const auto send = [&out] (const char* name, const auto& shown) {
            std::array<float, std::tuple_size_v<std::remove_cvref_t<decltype (shown)>>> values {};
            for (std::size_t i = 0; i < values.size(); ++i)
                values[i] = shown[i].load (std::memory_order_relaxed);
            out (name, std::span<const float> (values));
        };
        send ("shape", shownShape);
        send ("swing", shownSwing);
        send ("wave", shownWave);
        send ("bars", shownBars);
        send ("open", shownOpen);
        send ("places", shownPlaces);
        send ("turned", shownTurned);
        send ("reading", shownReading);
    }

private:
    template <std::size_t count>
    using Shown = std::array<std::atomic<float>, count>;

    template <std::size_t count>
    static void copy (Shown<count>& shown, const std::array<double, count>& values) noexcept
    {
        for (std::size_t i = 0; i < count; ++i)
            shown[i].store (static_cast<float> (values[i]), std::memory_order_relaxed);
    }

    // About 60 times a second.
    void show (const Controls& c) noexcept
    {
        copy (shownShape, sound->pictures.shape);
        copy (shownSwing, sound->pictures.swing);
        copy (shownWave, sound->pictures.wave);
        copy (shownBars, sound->pictures.bars);
        copy (shownOpen, sound->pictures.open);
        copy (shownPlaces, sound->places());
        copy (shownTurned, sound->turned());
        const auto drift = sound->drift();
        // In the order the page takes them apart in.
        copy (shownReading, std::array<double, readings> { sound->pitchNow(), sound->lengthNow(), static_cast<double> (c.ends), sound->placeNow(),
                                                            static_cast<double> (sound->memoryNow()), sound->stepNow(), sound->loudness(), drift[0], drift[1],
                                                            static_cast<double> (loudIn), sound->sending()[fromBrightness] });
        loudIn = 0.0f;
    }

    void press (const Settings& settings) noexcept
    {
        resets.take (settings.resets);
        resetPressed = resetPressed || (settings.webReset && ! wasReset);
        examplePressed = examplePressed || (settings.webExample && ! wasExample);
        couplingLow = settings.controls.set[toCoupling] < 0.05;
        for (std::size_t column = 0; column < columnCount; ++column)
            if (settings.next[column] && ! wasNext[column])
            {
                nextPressed[column] = true;
                nextSource[column] = (settings.controls.sources[column] + 1) % sourceCount;
            }
        wasReset = settings.webReset;
        wasExample = settings.webExample;
        wasNext = settings.next;
    }

    static void raise (std::atomic<float>& peak, float value) noexcept
    {
        auto now = peak.load (std::memory_order_relaxed);
        while (value > now && ! peak.compare_exchange_weak (now, value, std::memory_order_relaxed)) {}
    }

    std::uint32_t seed;
    double rate = 48000.0;
    bool prepared = false;
    rumination::Input input;
    std::unique_ptr<Sound> sound;
    Sound::Block inLeft {}, inRight {}, outLeft {}, outRight {};
    std::size_t filled = 0;

    params::Resets<resetButtons.size()> resets { resetButtons };
    std::array<bool, columnCount> wasNext {}, nextPressed {};
    std::array<std::size_t, columnCount> nextSource {};
    bool wasReset = false, wasExample = false, resetPressed = false, examplePressed = false, couplingLow = false;

    static constexpr std::size_t readings = 11;
    int untilShown = 0;
    float loudIn = 0.0f;
    std::array<std::atomic<float>, 2> shownPeaks {};
    Shown<Sound::points> shownShape {}, shownSwing {};
    Shown<Sound::wavePoints> shownWave {};
    Shown<Sound::barCount> shownBars {}, shownOpen {};
    Shown<targetCount> shownPlaces {};
    Shown<columnCount> shownTurned {};
    Shown<readings> shownReading {};
};
}
