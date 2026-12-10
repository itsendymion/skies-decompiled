typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ViTiming {
    u8 field_00;
    u8 pad_01;
    u16 field_02;
    u16 field_04;
    u16 field_06;
    u16 field_08;
    u16 field_0A;
} ViTiming;

typedef struct ViState {
    char pad_00[0xF6];
    u16 field_F6;
    char pad_F8[2];
    u16 field_FA;
    char pad_FC[0x34];
    void *field_130;
    char pad_134[0x10];
    ViTiming *field_144;
} ViState;

u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 enabled);
void fn_8023E788(u16 arg0, u16 arg1, u8 arg2, u16 arg3, u16 arg4, u16 arg5, u16 arg6, u16 arg7, void *arg8);

extern ViState lbl_803181C8;

void fn_8023F688(void *arg0) {
    ViState *state;
    u32 enabled;
    ViTiming *timing;

    state = &lbl_803181C8;
    enabled = OSDisableInterrupts();
    state->field_130 = arg0;
    timing = state->field_144;
    fn_8023E788(
        state->field_FA,
        state->field_F6,
        timing->field_00,
        timing->field_02,
        timing->field_04,
        timing->field_06,
        timing->field_08,
        timing->field_0A,
        state->field_130);
    OSRestoreInterrupts(enabled);
}
