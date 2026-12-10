typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct SynthVoiceVariables {
    char prefix[0xAC];
    s32 local_variables[16];
} SynthVoiceVariables;

typedef struct MacroStep {
    u32 parameter_0;
    u32 parameter_1;
} MacroStep;

extern s32 lbl_8032BDEC[];
extern u16 fn_80282FEC(SynthVoiceVariables *voice, u8 index);
extern void fn_802830E8(SynthVoiceVariables *voice, u8 index, s32 value);

static inline s32 get_variable_32(SynthVoiceVariables *voice, u32 controller,
                                  u8 index)
{
    if (controller != 0) {
        return fn_80282FEC(voice, index);
    }

    index &= 0x1F;
    return index < 16 ? voice->local_variables[index]
                      : lbl_8032BDEC[index - 16];
}

static inline s16 get_variable(SynthVoiceVariables *voice, u32 controller,
                               u8 index)
{
    return get_variable_32(voice, controller, index);
}

static inline void set_variable_32(SynthVoiceVariables *voice, u32 controller,
                                   u8 index, s32 value)
{
    if (controller != 0) {
        fn_802830E8(voice, index, value);
        return;
    }

    index &= 0x1F;
    if (index < 16) {
        voice->local_variables[index] = value;
    } else {
        lbl_8032BDEC[index - 16] = value;
    }
}

static inline void set_variable(SynthVoiceVariables *voice, u32 controller,
                                u8 index, s16 value)
{
    set_variable_32(voice, controller, index, value);
}

void fn_80276764(SynthVoiceVariables *voice, MacroStep *step, u8 operation)
{
    s16 first;
    s16 second;
    s32 result;

    first = get_variable(voice, (u8)(step->parameter_0 >> 24),
                         step->parameter_1);
    if (operation == 4) {
        second = step->parameter_1 >> 8;
    } else {
        second = get_variable(voice, (u8)(step->parameter_1 >> 8),
                              step->parameter_1 >> 16);
    }

    switch (operation) {
    case 4:
    case 0:
        result = first + second;
        break;
    case 1:
        result = first - second;
        break;
    case 2:
        result = first * second;
        break;
    case 3:
        result = second != 0 ? first / second : 0;
        break;
    }

    set_variable(voice, (u8)(step->parameter_0 >> 8),
                 (u8)(step->parameter_0 >> 16),
                 result < -0x8000 ? -0x8000
                 : result > 0x7FFF ? 0x7FFF
                                   : result);
}
