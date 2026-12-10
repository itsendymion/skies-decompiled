#include "musyx_synth_voice_types.h"

typedef struct MusyxSynthVoice MusyxSynthVoice;

extern MusyxU16 fn_80281E38(MusyxU8 controller,
                            MusyxU8 channel,
                            MusyxU8 set);

static inline MusyxU8 translate_controller(
    MusyxU8 controller)
{
    switch (controller) {
    case 0x80:
        controller = 0x80;
        break;
    case 0x81:
        controller = 0x82;
        break;
    case 0x82:
        controller = 0xA0;
        break;
    case 0x83:
        controller = 0xA1;
        break;
    case 0x84:
        controller = 0x83;
        break;
    case 0x85:
        controller = 0x84;
        break;
    case 0x86:
        controller = 0xA2;
        break;
    case 0x87:
        controller = 0xA3;
        break;
    case 0x88:
        controller = 0xA4;
        break;
    }
    return controller;
}

static inline MusyxS16 voice_lfo_value(
    MusyxSynthVoice *voice, MusyxU32 index)
{
    return *(MusyxS16 *)((MusyxU8 *)voice +
                         0x1C4 + index * 0xC);
}

static inline MusyxU8 voice_midi(MusyxSynthVoice *voice)
{
    return *((MusyxU8 *)voice + 0x121);
}

static inline MusyxU8 voice_midi_set(
    MusyxSynthVoice *voice)
{
    return *((MusyxU8 *)voice + 0x122);
}

MusyxU16 fn_80282FEC(MusyxSynthVoice *voice,
                     MusyxU8 controller)
{
    MusyxU16 value;

    switch (translate_controller(controller)) {
    case 0xA0:
        value = (voice_lfo_value(voice, 0) << 1) +
                0x2000;
        break;
    case 0xA1:
        value = (voice_lfo_value(voice, 1) << 1) +
                0x2000;
        break;
    default:
        value = voice_midi(voice) != 0xFF
                    ? fn_80281E38(controller,
                                  voice_midi(voice),
                                  voice_midi_set(voice))
                    : 0;
        break;
    }

    return value;
}
