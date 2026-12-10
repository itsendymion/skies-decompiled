typedef signed int s32;
typedef unsigned int u32;

typedef struct OSContext OSContext;
typedef void (*EXICallback)(s32 channel, OSContext* context);

typedef struct EXIControl {
    EXICallback exiCallback;
    EXICallback tcCallback;
    EXICallback extCallback;
    volatile u32 state;
    int immLen;
    unsigned char* immBuf;
    u32 dev;
    u32 id;
    s32 idTime;
    int items;
    struct {
        u32 dev;
        EXICallback callback;
    } queue[3];
} EXIControl;

extern EXIControl Ecb_8031D648[3];
extern void __OSMaskInterrupts(u32 mask);
extern void __OSUnmaskInterrupts(u32 mask);
extern void* fn_802355DC(s32 interrupt);

void fn_80263534(s32 channel, EXIControl* control) {
    EXIControl* channel2;

    channel2 = &Ecb_8031D648[2];
    switch (channel) {
    case 0:
        if ((control->exiCallback == 0 && channel2->exiCallback == 0)
            || (control->state & 0x10)) {
            __OSMaskInterrupts(0x410000);
        } else {
            __OSUnmaskInterrupts(0x410000);
        }
        break;
    case 1:
        if (control->exiCallback == 0 || (control->state & 0x10)) {
            __OSMaskInterrupts(0x80000);
        } else {
            __OSUnmaskInterrupts(0x80000);
        }
        break;
    case 2:
        if (fn_802355DC(0x19) == 0 || (control->state & 0x10)) {
            __OSMaskInterrupts(0x40);
        } else {
            __OSUnmaskInterrupts(0x40);
        }
        break;
    }
}
