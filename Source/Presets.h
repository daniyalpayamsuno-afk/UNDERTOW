#pragma once
#include <array>
namespace undertow
{
struct Preset { const char* name; float pull, length, mix; };
inline constexpr std::array<const char*, 5> categories {
    "Vortex", "Vocals", "Drums & Percussion", "Melody", "Transitions"
};
inline constexpr std::array<Preset, 50> presets {{
    {"VORTEX", 57, 46, 69},
    {"Soft Current", 26, 36, 42},
    {"Coastal Turn", 48, 58, 47},
    {"Glass Draw", 38, 31, 64},
    {"Low Tide", 31, 16, 31},
    {"Half Pull", 52, 54, 57},
    {"Short Spiral", 67, 17, 53},
    {"Blue Undertow", 62, 68, 75},
    {"Deep Swirl", 78, 76, 72},
    {"Wide Draw", 49, 89, 62},

    {"Vocal Inhale", 39, 29, 44},
    {"Quiet Before", 28, 25, 36},
    {"Adlib Suction", 72, 43, 70},
    {"Silk Pickup", 45, 34, 57},
    {"Half-Bar Breath", 37, 72, 51},
    {"Return Whisper", 59, 42, 46},
    {"Hook Sweep", 64, 61, 80},
    {"Backward Vowel", 42, 49, 66},
    {"Verse Pull", 52, 38, 55},
    {"Chorus Intake", 67, 56, 73},

    {"Snare Inrush", 67, 19, 75},
    {"Kick Draw", 43, 16, 52},
    {"Hat Suck", 60, 13, 54},
    {"Clap Pickup", 72, 23, 62},
    {"Drum Vacuum", 83, 32, 79},
    {"Side Percussion", 65, 30, 55},
    {"Reverse Ghost", 48, 24, 48},
    {"Hollow Break", 58, 68, 64},
    {"Metal Pickup", 77, 39, 68},
    {"Stutter Crest", 91, 12, 70},

    {"Pluck Inlet", 54, 33, 67},
    {"Glass Keys", 47, 41, 61},
    {"Reverse Strings", 52, 71, 70},
    {"Siren Intake", 83, 59, 81},
    {"Muted Guitar", 51, 36, 57},
    {"Cloud Drift", 31, 81, 59},
    {"Chords Below", 46, 77, 63},
    {"Piano Inrush", 56, 54, 74},
    {"Frost Arp", 70, 34, 52},
    {"Grained Water", 82, 67, 74},

    {"Pre-Drop Pocket", 84, 27, 88},
    {"Black Crest", 92, 42, 91},
    {"Hard Landing", 95, 32, 95},
    {"Long Descent", 77, 89, 82},
    {"Fast Pickup", 88, 7, 72},
    {"Washout", 63, 95, 94},
    {"One Beat Down", 74, 100, 84},
    {"Pull to Silence", 100, 71, 90},
    {"Deepest Cut", 94, 93, 98},
    {"Full Vortex", 100, 100, 100},
}};
static_assert(presets.size() == categories.size() * 10);
}
