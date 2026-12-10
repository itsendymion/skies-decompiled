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

void fn_80279FB8(MusyxU8 musicOnly)
{
    MusyxU32 voice;

    for (voice = 0; voice < lbl_8032B388.voiceCount; ++voice) {
        if (voice_at(voice)->address != 0) {
            if (musicOnly == 0 ||
                (musicOnly != 0 && voice_at(voice)->effectsVoice == 0)) {
                fn_80279CC0(voice);
            }
        } else {
            fn_80279CC0(voice);
        }
    }
}
