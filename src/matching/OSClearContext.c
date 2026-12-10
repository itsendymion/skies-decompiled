typedef unsigned short u16;

typedef struct OSContext {
    char padding_000[0x1A0];
    u16 mode_1A0;
    u16 state_1A2;
} OSContext;

extern OSContext *CurrentFPUContext_800000D8 : 0x800000D8;

void OSClearContext(OSContext *context)
{
    context->mode_1A0 = 0;
    context->state_1A2 = 0;
    if (context == CurrentFPUContext_800000D8) {
        CurrentFPUContext_800000D8 = 0;
    }
}
