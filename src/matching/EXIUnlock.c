typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef void (*EXICallback)(s32 channel, void *context);

typedef struct EXIQueueEntry {
    u32 device;
    EXICallback callback;
} EXIQueueEntry;

typedef struct EXIControl {
    EXICallback exiCallback;
    EXICallback tcCallback;
    EXICallback extCallback;
    volatile u32 state;
    s32 immediateLength;
    u8 *immediateBuffer;
    u32 device;
    s32 id;
    s32 idTime;
    s32 items;
    EXIQueueEntry queue[3];
} EXIControl;

extern EXIControl Ecb_8031D648[];
extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32 enabled);
extern void fn_80263534(s32 channel, EXIControl *control);
extern void *fn_8025C768(void *dest, const void *source, u32 size);

s32 EXIUnlock(s32 channel)
{
    EXIControl *control;
    s32 enabled;
    EXICallback callback;

    control = (EXIControl *)((u8 *)Ecb_8031D648 + (channel << 6));
    enabled = OSDisableInterrupts();

    if (!(control->state & 0x10)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    control->state &= ~0x10;
    fn_80263534(channel, control);

    if (control->items > 0) {
        callback = control->queue[0].callback;
        if (--control->items > 0) {
            fn_8025C768(&control->queue[0], &control->queue[1],
                        control->items * sizeof(EXIQueueEntry));
        }
        callback(channel, 0);
    }

    OSRestoreInterrupts(enabled);
    return 1;
}
