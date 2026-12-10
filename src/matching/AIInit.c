typedef unsigned char u8;
typedef unsigned int u32;
typedef int BOOL;
typedef long long OSTime;

typedef void (*AISCallback)(u32 count);
typedef void (*AIDCallback)(void);

extern volatile u32 __AIRegs[8] : 0xCC006C00;
extern u32 __OSBusClock : 0x800000F8;

extern const char *__AIVersion;
extern AISCallback __AIS_Callback;
extern AIDCallback __AID_Callback;
extern u8 *__CallbackStack;
extern BOOL __AI_init_flag;
extern OSTime bound_32KHz;
extern OSTime bound_48KHz;
extern OSTime min_wait;
extern OSTime max_wait;
extern OSTime buffer;

extern void OSRegisterVersion(const char *version);
extern void *__OSSetInterruptHandler(int interrupt, void *handler);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void __AI_set_stream_sample_rate(u32 rate);
extern void __AIDHandler(int interrupt, void *context);
extern void __AISHandler(int interrupt, void *context);

#define TRUE 1
#define AI_SAMPLERATE_32KHZ 0
#define AI_SAMPLERATE_48KHZ 1
#define OS_TIMER_CLOCK (__OSBusClock / 4)
#define OSNanosecondsToTicks(nsec) \
    (((nsec) * (OS_TIMER_CLOCK / 125000)) / 8000)

#define OLD_SET_REG_FIELD(reg, size, shift, value) \
    ((reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | \
             ((u32)(value) << (shift)))

void AIResetStreamSampleCount(void) {
    __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
}

void AISetStreamTrigger(u32 trigger) {
    __AIRegs[3] = trigger;
}

void AISetStreamVolLeft(u8 volume) {
    OLD_SET_REG_FIELD(__AIRegs[1], 8, 0, volume);
}

void AISetStreamVolRight(u8 volume) {
    OLD_SET_REG_FIELD(__AIRegs[1], 8, 8, volume);
}

void AISetDSPSampleRate(u32 rate);

void AIInit(u8 *stack) {
    if (__AI_init_flag != TRUE) {
        OSRegisterVersion(__AIVersion);

        bound_32KHz = OSNanosecondsToTicks(31524);
        bound_48KHz = OSNanosecondsToTicks(42024);
        min_wait = OSNanosecondsToTicks(42000);
        max_wait = OSNanosecondsToTicks(63000);
        buffer = OSNanosecondsToTicks(3000);
        AISetStreamVolRight(0);
        AISetStreamVolLeft(0);
        AISetStreamTrigger(0);
        AIResetStreamSampleCount();
        __AI_set_stream_sample_rate(AI_SAMPLERATE_48KHZ);
        AISetDSPSampleRate(AI_SAMPLERATE_32KHZ);
        __AIS_Callback = 0;
        __AID_Callback = 0;
        __CallbackStack = stack;
        __OSSetInterruptHandler(5, __AIDHandler);
        __OSUnmaskInterrupts(0x04000000);
        __OSSetInterruptHandler(8, __AISHandler);
        __OSUnmaskInterrupts(0x00800000);
        __AI_init_flag = TRUE;
    }
}
