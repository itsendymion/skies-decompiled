#include "musyx_synth_voice_types.h"

typedef struct MusyxFxEntry {
    MusyxU16 id;
    MusyxU16 macro;
    MusyxU8 maxVoices;
    MusyxU8 priority;
    MusyxU8 volume;
    MusyxU8 panning;
    MusyxU8 key;
    MusyxU8 voiceGroup;
} MusyxFxEntry;

extern MusyxFxEntry *fn_80273AC8(MusyxU16 effectId);
extern MusyxU32 fn_8026B1F0(
    MusyxU16 macroId, MusyxU8 priority, MusyxU8 maxVoices,
    MusyxU8 key, MusyxU8 volume, MusyxU8 panning,
    MusyxU8 midiChannel, MusyxU8 midiSet, MusyxU8 section,
    MusyxU16 step, MusyxU16 trackId, MusyxU8 volumeGroup,
    MusyxU32 voiceFlags, MusyxU8 studio,
    MusyxU32 initialTimeDelay);

MusyxU32 fn_8026CBBC(MusyxU16 effectId, MusyxU8 volume,
                     MusyxU8 panning, MusyxU8 studio,
                     MusyxU32 initialTimeDelay)
{
    MusyxFxEntry *effect;
    MusyxU32 voiceId;

    voiceId = 0xFFFFFFFF;
    effect = fn_80273AC8(effectId);
    if (effect != 0) {
        if (volume == 0xFF) {
            volume = effect->volume;
        }
        if (panning == 0xFF) {
            panning = effect->panning;
        }

        voiceId = fn_8026B1F0(
            effect->macro, effect->priority, effect->maxVoices,
            effect->key | 0x80, volume, panning, 0xFF, 0xFF,
            0, 0, 0xFF, effect->voiceGroup, 0, studio,
            initialTimeDelay);
    }

    return voiceId;
}
