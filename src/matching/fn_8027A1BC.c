#include "musyx_synth_voice_types.h"

extern MusyxU8 lbl_80339588[64];
extern MusyxU8 lbl_803395C8[8][16];

MusyxU32 fn_8027A1BC(MusyxSynthVoicePrefix *voice)
{
    MusyxU32 index;

    if (voice->voiceId != 0xFFFFFFFF && voice->midiChannel != 0xFF) {
        index = voice->voiceId & 0xFF;
        if (voice->midiSet == 0xFF) {
            if (lbl_80339588[index] == index) {
                return 1;
            }
        } else if (lbl_803395C8[voice->midiSet][voice->midiChannel] == index) {
            return 1;
        }
    }
    return 0;
}
