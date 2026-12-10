typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef void (*OSExceptionHandler)(u8 exception, void *context);

typedef struct Fn80234444State {
    u32 field_00;
    u32 field_04;
    const char *field_08;
    u8 pad_0C[4];
    u8 context[0x2C8];
} Fn80234444State;

extern Fn80234444State lbl_80317278;

extern void OSDisableInterrupts(void);
extern void OSDisableScheduler(void);
extern void OSClearContext(void *context);
extern void OSSetCurrentContext(void *context);
extern void __OSStopAudioSystem(void);
extern void fn_80241A5C(u32 value);
extern void fn_80241A88(u32 value);
extern void fn_8023DFB0(void);
extern void fn_8023F688(void *arg0);
extern void fn_8023F4E4(void);
extern void OSEnableInterrupts(void);
extern s32 fn_8023F704(void);
extern s32 fn_802363C8(s32 final);
extern void __OSSetExceptionHandler(u8 exception,
                                    OSExceptionHandler handler);
extern void OSDefaultExceptionHandler(u8 exception, void *context);
extern void fn_8024DEA8(void);
extern void OSSetArenaLo(void *arenaLo);
extern void OSSetArenaHi(void *arenaHi);
extern void *OSGetArenaHi(void);
extern void fn_802336A4(void (*callback)(void), void **stack);
extern void fn_80234540(void);

void fn_80234444(u32 *arg0, u32 *arg1, const char *arg2)
{
    Fn80234444State *state = &lbl_80317278;
    volatile u32 *lowMemory = (volatile u32 *)0x80000000;
    s32 start;

    OSDisableInterrupts();
    OSDisableScheduler();
    OSClearContext(state->context);
    OSSetCurrentContext(state->context);
    __OSStopAudioSystem();
    fn_80241A5C(0);
    fn_80241A88(0);
    fn_8023DFB0();
    fn_8023F688((void *)1);
    fn_8023F4E4();
    OSEnableInterrupts();

    start = fn_8023F704();
    while (fn_8023F704() - start < 1) {
    }

    while (!fn_802363C8(0)) {
    }

    OSDisableInterrupts();
    fn_802363C8(1);
    __OSSetExceptionHandler(8, OSDefaultExceptionHandler);
    fn_8024DEA8();
    OSSetArenaLo((void *)0x81200000);
    OSSetArenaHi((void *)lowMemory[0x38 / sizeof(u32)]);

    state->field_00 = *arg0;
    state->field_04 = *arg1;
    state->field_08 = arg2;

    fn_802336A4(fn_80234540, (void **)OSGetArenaHi());
}
