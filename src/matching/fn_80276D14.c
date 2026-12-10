typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct VoiceIdList {
    void *previous;
    void *next;
    u32 voice_id;
} VoiceIdList;

typedef struct SynthVoiceIdState {
    char prefix_00[0xAC];
    s32 local_variables[16];
    char prefix_EC[0x0C];
    VoiceIdList *voice_id_list;
    char prefix_FC[0x0C];
    u32 last_voice_id;
} SynthVoiceIdState;

typedef struct MacroStep {
    u32 parameter_0;
    u32 parameter_1;
} MacroStep;

extern s32 lbl_8032BDEC[];

static inline void set_variable_32(SynthVoiceIdState *voice, u8 index,
                                   s32 value)
{
    index &= 0x1F;
    if (index < 16) {
        voice->local_variables[index] = value;
    } else {
        lbl_8032BDEC[index - 16] = value;
    }
}

void fn_80276D14(SynthVoiceIdState *voice, MacroStep *step)
{
    if ((u8)(step->parameter_0 >> 16) == 0) {
        set_variable_32(voice, (u8)(step->parameter_0 >> 8),
                        voice->voice_id_list->voice_id);
    } else {
        set_variable_32(voice, (u8)(step->parameter_0 >> 8),
                        voice->last_voice_id);
    }
}
