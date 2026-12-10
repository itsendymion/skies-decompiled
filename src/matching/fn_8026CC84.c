#include "musyx_synth_voice_full_types.h"

extern MusyxSynthVoice *lbl_80347CB0;

extern MusyxU32 fn_80278E4C(MusyxU32 voiceId);
extern void fn_8028161C(MusyxU8 controller, MusyxU8 midiChannel,
                        MusyxU8 midiSet, MusyxU8 value);

MusyxU32 fn_8026CC84(MusyxU32 voiceId, MusyxU8 controller, MusyxU8 value)
{
    MusyxU32 index;
    MusyxU32 result;

    result = 0;
    voiceId = fn_80278E4C(voiceId);

    while (voiceId != 0xFFFFFFFF) {
        index = voiceId & 0xFF;
        if (voiceId == lbl_80347CB0[index].prefix.voiceId) {
            if ((lbl_80347CB0[index].prefix.controlFlags & 2) != 0) {
                fn_8028161C(controller, index,
                            lbl_80347CB0[index].setup.midiSet, value);
            } else {
                fn_8028161C(controller, index,
                            lbl_80347CB0[index].prefix.midiSet, value);
            }

            voiceId = lbl_80347CB0[index].prefix.childVoiceId;
            result = 1;
        } else {
            return result;
        }
    }

    return result;
}
