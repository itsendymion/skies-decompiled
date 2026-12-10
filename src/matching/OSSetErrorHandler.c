typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int BOOL;

typedef u16 OSError;
typedef void (*OSErrorHandler)(void);

typedef struct OSContext {
    unsigned char pad_000[0x90];
    u64 fpr[32];
    unsigned char pad_190[4];
    u32 fpscr;
    unsigned char pad_198[4];
    u32 srr1;
    unsigned char pad_1A0[2];
    u16 state;
    unsigned char pad_1A4[0x24];
    u64 psf[32];
} OSContext;

typedef struct OSThread {
    OSContext context;
    unsigned char pad_2C8[0x34];
    struct OSThread *nextActive;
} OSThread;

extern OSErrorHandler __OSErrorTable[];
extern u32 lbl_80346878;
extern OSThread *__OSActiveThreadHead : 0x800000DC;
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern u32 PPCMfmsr(void);
extern void PPCMtmsr(u32 msr);
extern u32 PPCMffpscr(void);
extern void PPCMtfpscr(u32 fpscr);

OSErrorHandler OSSetErrorHandler(OSError error, OSErrorHandler handler)
{
    OSErrorHandler oldHandler;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    oldHandler = __OSErrorTable[error];
    __OSErrorTable[error] = handler;

    if (error == 16) {
        u32 msr;
        u32 fpscr;
        OSThread *thread;

        msr = PPCMfmsr();
        PPCMtmsr(msr | 0x2000);
        fpscr = PPCMffpscr();
        if (handler) {
            for (thread = __OSActiveThreadHead; thread;
                 thread = thread->nextActive) {
                thread->context.srr1 |= 0x900;
                if ((thread->context.state & 1) == 0) {
                    int i;
                    thread->context.state |= 1;
                    for (i = 0; i < 32; ++i) {
                        thread->context.fpr[i] = (u64)-1;
                        thread->context.psf[i] = (u64)-1;
                    }
                    thread->context.fpscr = 4;
                }
                thread->context.fpscr |= lbl_80346878 & 0xF8;
                thread->context.fpscr &= 0x6005F8FF;
            }
            fpscr |= lbl_80346878 & 0xF8;
            msr |= 0x900;
        } else {
            for (thread = __OSActiveThreadHead; thread;
                 thread = thread->nextActive) {
                thread->context.srr1 &= ~0x900;
                thread->context.fpscr &= ~0xF8;
                thread->context.fpscr &= 0x6005F8FF;
            }
            fpscr &= ~0xF8;
            msr &= ~0x900;
        }

        fpscr &= 0x6005F8FF;
        PPCMtfpscr(fpscr);
        PPCMtmsr(msr);
    }

    OSRestoreInterrupts(enabled);
    return oldHandler;
}
