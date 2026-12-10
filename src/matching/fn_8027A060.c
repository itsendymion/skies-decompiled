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

void fn_80279CC0(MusyxU32 voice);

static inline MusyxSynthVoicePrefix *voice_at(MusyxU32 index)
{
    return (MusyxSynthVoicePrefix *)((MusyxU8 *)lbl_80347CB0 +
                                     index * 0x404);
}

void fn_8027A060(MusyxU16 *references)
{
    MusyxU32 voice;
    MusyxU16 macroId;

    for (voice = 0; voice < lbl_8032B388.voiceCount; ++voice) {
        if (voice_at(voice)->address == 0 &&
            voice_at(voice)->blocked == 0) {
            fn_80279CC0(voice);
        }
    }

    while (*references != 0xFFFF) {
        if ((*references & 0x8000) != 0) {
            macroId = *references & 0x3FFF;
            while (macroId <= references[1]) {
                for (voice = 0; voice < lbl_8032B388.voiceCount; ++voice) {
                    if (voice_at(voice)->address != 0 &&
                        macroId == voice_at(voice)->macroId) {
                        fn_80279CC0(voice);
                    }
                }
                ++macroId;
            }
            references += 2;
        } else {
            for (voice = 0; voice < lbl_8032B388.voiceCount; ++voice) {
                if (voice_at(voice)->address != 0 &&
                    *references == voice_at(voice)->macroId) {
                    fn_80279CC0(voice);
                }
            }
            ++references;
        }
    }
}
