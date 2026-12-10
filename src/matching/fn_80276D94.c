typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

#pragma push
#pragma pack(4)
typedef struct SynthVoiceKeyGroupState {
    char prefix_00[0x34];
    void *macro_address;
    char prefix_38[0xCC];
    u8 key_group;
    char prefix_105[0x0F];
    u64 flags;
    char suffix_11C[0x2E8];
} SynthVoiceKeyGroupState;
#pragma pop

typedef struct SynthConfiguration {
    char prefix_00[0x210];
    u8 voice_count;
} SynthConfiguration;

typedef struct MacroStep {
    u32 parameter_0;
    u32 parameter_1;
} MacroStep;

extern SynthConfiguration lbl_8032B388;
extern SynthVoiceKeyGroupState *lbl_80347CB0;
extern void fn_80277FC4(SynthVoiceKeyGroupState *voice);
extern void fn_80279CC0(u32 voice_index);

void fn_80276D94(SynthVoiceKeyGroupState *voice, MacroStep *step)
{
    u32 index;
    u8 key_group;
    u32 kill;

    voice->key_group = 0;
    key_group = (u8)(step->parameter_0 >> 8);
    kill = (u8)(step->parameter_0 >> 16) != 0;

    if (key_group != 0) {
        for (index = 0; index < lbl_8032B388.voice_count; index++) {
            if (lbl_80347CB0[index].macro_address != 0 &&
                (lbl_80347CB0[index].flags & 2) == 0 &&
                key_group == lbl_80347CB0[index].key_group) {
                if (kill == 0) {
                    fn_80277FC4(&lbl_80347CB0[index]);
                } else {
                    fn_80279CC0(index);
                }
            }
        }
        voice->key_group = key_group;
    }
}
