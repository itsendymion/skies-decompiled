typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ViState {
    u8 pad_000[0xF0];
    u32 display_0F0;
    u8 pad_0F4[0x2C];
    void *next_frame_buffer_120;
    u32 field_124;
    u32 field_128;
    u8 pad_12C[0x10];
    u32 field_13C;
    u32 field_140;
} ViState;

extern ViState lbl_803181C8;
extern u32 lbl_80347AB0;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern void fn_8023E4B4(u32 *display, u32 *field_124, u32 *field_128,
                       u32 *field_13C, u32 *field_140);

void fn_8023F614(void *frame_buffer) {
    ViState *state;
    u32 enabled;

    state = &lbl_803181C8;
    enabled = OSDisableInterrupts();
    state->next_frame_buffer_120 = frame_buffer;
    lbl_80347AB0 = 1;
    fn_8023E4B4(&state->display_0F0, &state->field_124, &state->field_128,
                &state->field_13C, &state->field_140);
    OSRestoreInterrupts(enabled);
}
