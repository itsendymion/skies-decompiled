#include "musyx_synth_voice_types.h"

typedef struct MusyxPlaybackInfo {
    MusyxU32 frequency;
    MusyxU8 stereo;
    MusyxU8 bits;
    MusyxS8 deviceName[256];
    MusyxS8 versionText[256];
} MusyxPlaybackInfo;

typedef struct MusyxSynthInfo {
    MusyxU32 mixFrequency;
    MusyxU32 sampleCount;
    MusyxPlaybackInfo playback;
    MusyxU8 voiceCount;
    MusyxU8 maxMusicVoices;
    MusyxU8 maxEffectsVoices;
    MusyxU8 studioCount;
} MusyxSynthInfo;

extern MusyxSynthInfo lbl_8032B388;
extern MusyxSynthVoicePrefix *lbl_80347CB0;
extern MusyxSynthVoicePrefix *lbl_80347D2C;
extern MusyxSynthVoicePrefix *lbl_80347D28;
extern MusyxU64 lbl_80347D20;

static inline MusyxSynthVoicePrefix *voice_at(MusyxU32 index)
{
    return (MusyxSynthVoicePrefix *)((MusyxU8 *)lbl_80347CB0 +
                                     index * 0x404);
}

void fn_8027889C(void)
{
    MusyxU32 voice;

    lbl_80347D2C = 0;
    lbl_80347D28 = 0;
    lbl_80347D20 = 0;

    for (voice = 0; voice < lbl_8032B388.voiceCount; ++voice) {
        voice_at(voice)->address = 0;
        voice_at(voice)->macroState = 2;
        voice_at(voice)->loopCount = 0;
    }
}
