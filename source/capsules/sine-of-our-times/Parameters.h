#pragma once

#include "../../params/Params.h"

// Every control on the page (ui/index.html), with the sketch's ids, ranges, defaults and CCs (handoff/sketch.html). A
// percentage is 0 to 100 here and 0 to 1 on the page, which the plugin doesn't see: they exchange positions.
//
// The modulation grid is 20 knobs (a column into a row), what each column follows and what each row moves. The options of
// those two are in the order of Sound.h's Source and Target.
namespace capsule::param
{
inline constexpr params::FloatParameter pitch { "pitch", "Pitch", 32.0f, 440.0f, 82.4f, 0.3f, "Hz", 1 };
inline constexpr params::FloatParameter interval { "interval", "Interval", 1.0f, 4.0f, 1.5f, 0.6f, "x", 1 };
inline constexpr params::FloatParameter beat { "beat", "Beat", 0.02f, 18.0f, 0.55f, 0.3f, "Hz", 1 };
inline constexpr params::FloatParameter fold { "fold", "Fold", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter drive { "drive", "From Tones", 0.0f, 100.0f, 60.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter tubeInput { "tube_input", "From Input", 0.0f, 100.0f, 70.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter length { "length", "Length", 0.3f, 8.5f, 4.16f, 0.45f, "m", 1 };
inline constexpr params::FloatParameter place { "place", "Listen", 2.0f, 98.0f, 21.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter ring { "ring", "Ring", 0.1f, 30.0f, 4.0f, 0.35f, "s", 1 };
inline constexpr params::FloatParameter strain { "strain", "Strain", 0.0f, 100.0f, 30.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter rate { "rate", "Rate", 0.1f, 12.0f, 1.5f, 0.4f, "Hz", 1 };
inline constexpr params::FloatParameter hold { "hold", "Hold", 0.0f, 100.0f, 80.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter sift { "sift", "Sift", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter tonesLevel { "tones_level", "Tones Level", 0.0f, 100.0f, 35.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter tubeLevel { "tube_level", "Tube Level", 0.0f, 100.0f, 80.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter spaceLevel { "space_level", "Space Level", 0.0f, 100.0f, 30.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter coupling { "coupling", "Coupling", 0.0f, 100.0f, 50.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter volume { "volume", "Volume", -60.0f, 6.0f, 0.0f, 3.0f, "dB", 1 };
inline constexpr params::FloatParameter inputLevel { "input_level", "Input", -24.0f, 12.0f, 0.0f, 1.0f, "dB", 1 };
inline constexpr params::FloatParameter col1Row1 { "col1_row1", "Column 1 to Row 1", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col1Row2 { "col1_row2", "Column 1 to Row 2", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col1Row3 { "col1_row3", "Column 1 to Row 3", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col1Row4 { "col1_row4", "Column 1 to Row 4", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col1Row5 { "col1_row5", "Column 1 to Row 5", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col2Row1 { "col2_row1", "Column 2 to Row 1", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col2Row2 { "col2_row2", "Column 2 to Row 2", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col2Row3 { "col2_row3", "Column 2 to Row 3", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col2Row4 { "col2_row4", "Column 2 to Row 4", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col2Row5 { "col2_row5", "Column 2 to Row 5", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col3Row1 { "col3_row1", "Column 3 to Row 1", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col3Row2 { "col3_row2", "Column 3 to Row 2", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col3Row3 { "col3_row3", "Column 3 to Row 3", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col3Row4 { "col3_row4", "Column 3 to Row 4", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col3Row5 { "col3_row5", "Column 3 to Row 5", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col4Row1 { "col4_row1", "Column 4 to Row 1", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col4Row2 { "col4_row2", "Column 4 to Row 2", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col4Row3 { "col4_row3", "Column 4 to Row 3", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col4Row4 { "col4_row4", "Column 4 to Row 4", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter col4Row5 { "col4_row5", "Column 4 to Row 5", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
// Added after 0.1.0, so its version hint is 2.
inline constexpr params::FloatParameter voiceMix { "voice_mix", "Voice", 0.0f, 100.0f, 75.0f, 1.0f, "%", 2 };

#define SINE_SOURCES "Tones Beating", "Tube Level", "Overtones Bright", "Drift", "Memory Steps", "Input Level", "Input Bright"
#define SINE_TARGETS "Pitch", "Interval", "Beat", "Fold", "From Tones", "From Input", "Length", "Listen", \
                     "Ring", "Strain", "Rate", "Hold", "Sift", "Tones Level", "Tube Level", "Space Level", \
                     "Coupling", "Room", "Strike", "Damp"
inline constexpr params::SteppedParameter ends { "ends", "Ends", { "Open", "Half", "Shut" }, 3, 0, 1 };
inline constexpr params::SteppedParameter clock { "clock", "Step By", { "Rate", "Tones", "Input" }, 3, 0, 1 };
inline constexpr params::SteppedParameter space { "space", "Room", { "Room", "Chamber", "Hall", "Plate", "Spring", "Shimmer", "Space" }, 7, 2, 1 };
inline constexpr params::SteppedParameter col1Source { "col1_source", "Column 1 Source", { SINE_SOURCES }, 7, 0, 1 };
inline constexpr params::SteppedParameter col2Source { "col2_source", "Column 2 Source", { SINE_SOURCES }, 7, 1, 1 };
inline constexpr params::SteppedParameter col3Source { "col3_source", "Column 3 Source", { SINE_SOURCES }, 7, 4, 1 };
inline constexpr params::SteppedParameter col4Source { "col4_source", "Column 4 Source", { SINE_SOURCES }, 7, 3, 1 };
inline constexpr params::SteppedParameter row1Target { "row1_target", "Row 1 Target", { SINE_TARGETS }, 20, 0, 1 };
inline constexpr params::SteppedParameter row2Target { "row2_target", "Row 2 Target", { SINE_TARGETS }, 20, 3, 1 };
inline constexpr params::SteppedParameter row3Target { "row3_target", "Row 3 Target", { SINE_TARGETS }, 20, 6, 1 };
inline constexpr params::SteppedParameter row4Target { "row4_target", "Row 4 Target", { SINE_TARGETS }, 20, 9, 1 };
inline constexpr params::SteppedParameter row5Target { "row5_target", "Row 5 Target", { SINE_TARGETS }, 20, 12, 1 };
#undef SINE_SOURCES
#undef SINE_TARGETS

inline constexpr params::BoolParameter inputMute { "input_mute", "Input Mute", false, 1 };
inline constexpr params::BoolParameter strike { "strike", "Strike", false, 1 };
inline constexpr params::BoolParameter damp { "damp", "Damp", false, 1 };
inline constexpr params::BoolParameter col1Patch { "col1_patch", "Column 1 Next Source", false, 1 };
inline constexpr params::BoolParameter col2Patch { "col2_patch", "Column 2 Next Source", false, 1 };
inline constexpr params::BoolParameter col3Patch { "col3_patch", "Column 3 Next Source", false, 1 };
inline constexpr params::BoolParameter col4Patch { "col4_patch", "Column 4 Next Source", false, 1 };
inline constexpr params::BoolParameter row1Patch { "row1_patch", "Row 1 Patch", false, 1 };
inline constexpr params::BoolParameter row2Patch { "row2_patch", "Row 2 Patch", false, 1 };
inline constexpr params::BoolParameter row3Patch { "row3_patch", "Row 3 Patch", false, 1 };
inline constexpr params::BoolParameter row4Patch { "row4_patch", "Row 4 Patch", false, 1 };
inline constexpr params::BoolParameter row5Patch { "row5_patch", "Row 5 Patch", false, 1 };
inline constexpr params::BoolParameter tonesReset { "tones_reset", "Tones Reset", false, 1 };
inline constexpr params::BoolParameter stepsReset { "steps_reset", "Memory Reset", false, 1 };
inline constexpr params::BoolParameter tubeReset { "tube_reset", "Tube Reset", false, 1 };
inline constexpr params::BoolParameter webReset { "web_reset", "Modulation Reset", false, 1 };
inline constexpr params::BoolParameter webExample { "web_example", "Modulation Example", false, 1 };
inline constexpr params::BoolParameter heardReset { "heard_reset", "Output Reset", false, 1 };
inline constexpr params::BoolParameter fine { "fine", "Fine", false, 1 };

// Host parameter order: floats, then stepped, then bools.
inline constexpr std::array floats {
    &pitch, &interval, &beat, &fold, &drive, &tubeInput, &length, &place, &ring, &strain, &rate, &hold, &sift,
    &tonesLevel, &tubeLevel, &spaceLevel, &coupling, &volume, &inputLevel, &col1Row1, &col1Row2, &col1Row3,
    &col1Row4, &col1Row5, &col2Row1, &col2Row2, &col2Row3, &col2Row4, &col2Row5, &col3Row1, &col3Row2,
    &col3Row3, &col3Row4, &col3Row5, &col4Row1, &col4Row2, &col4Row3, &col4Row4, &col4Row5, &voiceMix
};
inline constexpr std::array stepped {
    &ends, &clock, &space, &col1Source, &col2Source, &col3Source, &col4Source, &row1Target, &row2Target,
    &row3Target, &row4Target, &row5Target
};
inline constexpr std::array bools {
    &inputMute, &strike, &damp, &col1Patch, &col2Patch, &col3Patch, &col4Patch, &row1Patch, &row2Patch,
    &row3Patch, &row4Patch, &row5Patch, &tonesReset, &stepsReset, &tubeReset, &webReset, &webExample,
    &heardReset, &fine
};
}
