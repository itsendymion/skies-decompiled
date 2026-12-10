typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct SynthVoiceVariables {
    char prefix[0xAC];
    s32 local_variables[16];
} SynthVoiceVariables;

extern s32 lbl_8032BDEC[];
extern u16 fn_80282FEC(SynthVoiceVariables *voice, u8 index);

s16 fn_802766FC(SynthVoiceVariables *voice, u32 controller, u8 index)
{
    s32 value;

    if (controller != 0) {
        value = fn_80282FEC(voice, index);
    } else {
        index &= 0x1F;
        value = index < 16 ? voice->local_variables[index]
                           : lbl_8032BDEC[index - 16];
    }

    return value;
}
