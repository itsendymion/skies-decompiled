typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct MacroStep {
    u32 parameter_0;
    u32 parameter_1;
} MacroStep;

typedef struct SynthVoiceCompareState {
    char prefix_00[0x34];
    MacroStep *macro_address;
    MacroStep *current_address;
    char prefix_3C[0x70];
    s32 local_variables[16];
} SynthVoiceCompareState;

extern s32 lbl_8032BDEC[];
extern u16 fn_80282FEC(SynthVoiceCompareState *voice, u8 index);

static inline s32 get_variable_32(SynthVoiceCompareState *voice,
                                  u32 controller, u8 index)
{
    if (controller != 0) {
        return fn_80282FEC(voice, index);
    }

    index &= 0x1F;
    return index < 16 ? voice->local_variables[index]
                      : lbl_8032BDEC[index - 16];
}

void fn_80276984(SynthVoiceCompareState *voice, MacroStep *step, u8 comparison)
{
    s32 first;
    s32 second;
    u8 result;

    first = get_variable_32(voice, (u8)(step->parameter_0 >> 8),
                            (u8)(step->parameter_0 >> 16));
    second = get_variable_32(voice, (u8)(step->parameter_0 >> 24),
                             (u8)step->parameter_1);

    switch (comparison) {
    case 0:
        result = !(second - first);
        break;
    case 1:
        result = first < second;
        break;
    }

    if ((u8)(step->parameter_1 >> 8) != 0) {
        result = !result;
    }
    if (result != 0) {
        voice->current_address =
            voice->macro_address + (u16)(step->parameter_1 >> 16);
    }
}
