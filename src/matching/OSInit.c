typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed long long s64;
typedef int BOOL;
typedef s64 OSTime;

typedef struct OSBootInfo {
    u8 pad0[0x28];
    u32 memorySize;
    u32 consoleType;
    void *arenaLo;
    void *arenaHi;
} OSBootInfo;

typedef struct BI2Debug {
    u8 pad0[0xC];
    u32 debugFlag;
    u8 pad1[0x14];
    u32 padSpec;
} BI2Debug;

typedef struct DVDDriveInfo {
    u8 data[0x20];
} DVDDriveInfo;

typedef struct DVDCommandBlock {
    u8 data[0x30];
} DVDCommandBlock;

typedef struct OSInitDriveCarrier {
    DVDDriveInfo info;
    DVDCommandBlock block;
} OSInitDriveCarrier;

typedef void (*InquiryCallbackType)(s32 result, void *block);

OSInitDriveCarrier DriveInfo_803171E0 __attribute__((aligned(32)));
extern BOOL AreWeInitialized_803478F0;
extern OSBootInfo *BootInfo_803478E0;
extern u32 *BI2DebugFlag_803478E4;
extern u32 BI2DebugFlagHolder_803478E8;
extern BOOL __OSIsGcam;
extern BOOL __OSInIPL;
extern OSTime __OSStartTime;
extern u32 __DVDLongFileNameFlag;
extern u32 __PADSpec;
extern const char *__OSVersion;
extern u8 __ArenaLo[];
extern u8 __ArenaHi[];
extern char _stack_addr[];
extern char lbl_802F93F8[];

extern OSTime __OSGetSystemTime(void);
extern void OSDisableInterrupts(void);
extern void PPCDisableSpeculation(void);
extern void PPCSetFpNonIEEEMode(void);
extern void OSSetArenaLo(void *arenaLo);
extern void OSSetArenaHi(void *arenaHi);
extern void *OSGetArenaLo(void);
extern void *OSGetArenaHi(void);
extern void OSExceptionInit_80231FD4(void);
extern void __OSInitSystemCall(void);
extern void OSInitAlarm(void);
extern void __OSModuleInit(void);
extern void __OSInterruptInit(void);
extern void __OSSetInterruptHandler(u32 exception, void *handler);
extern void __OSResetSWInterruptHandler(void);
extern void __OSContextInit(void);
extern void __OSCacheInit(void);
extern void EXIInit(void);
extern void SIInit(void);
extern void __OSInitSram(void);
extern void __OSThreadInit(void);
extern void __OSInitAudioSystem(void);
extern u32 PPCMfhid2(void);
extern void PPCMthid2(u32 value);
extern void __OSInitMemoryProtection(void);
extern void OSReport(const char *format, ...);
extern void OSRegisterVersion(const char *version);
extern void EnableMetroTRKInterrupts(void);
extern void ClearArena_80231AF8(void);
extern void OSEnableInterrupts(void);
extern void DVDInit(void);
extern void DCInvalidateRange(void *address, u32 size);
extern void InquiryCallback_80231C20(s32 result, void *block);
extern void DVDInquiryAsync(void *block, void *info, InquiryCallbackType callback);

#define OS_CONSOLE_RETAIL 0x00000000
#define OS_CONSOLE_DEVELOPMENT 0x10000000
#define OS_CONSOLE_TDEV 0x20000000
#define OS_CONSOLE_EMULATOR 0x10000000
#define OS_CONSOLE_PC_EMULATOR 0x10000001
#define OS_CONSOLE_ARTHUR 0x10000002
#define OS_CONSOLE_MINNOW 0x10000003

#define HI_MASK 0xFFFF0000
#define LO_MASK 0x0000FFFF

#pragma opt_propagation off
void OSInit(void) {
    BI2Debug *DebugInfo;
    void *debugArenaLo;
    u32 inputConsoleType;
    u32 tdev;
    char *strings;

    strings = lbl_802F93F8;

    if (AreWeInitialized_803478F0 == 0) {
        AreWeInitialized_803478F0 = 1;
        __OSStartTime = __OSGetSystemTime();
        OSDisableInterrupts();
        PPCDisableSpeculation();
        PPCSetFpNonIEEEMode();

        BI2DebugFlag_803478E4 = 0;
        BootInfo_803478E0 = (OSBootInfo *)0x80000000;
        __DVDLongFileNameFlag = 0;
        DebugInfo = (BI2Debug *)*(u32 *)0x800000F4;
        if (DebugInfo != 0) {
            BI2DebugFlag_803478E4 = &DebugInfo->debugFlag;
            __PADSpec = DebugInfo->padSpec;
            *(u8 *)0x800030E8 = (u8)*BI2DebugFlag_803478E4;
            *(u8 *)0x800030E9 = (u8)__PADSpec;
        } else if (((OSBootInfo *)0x80000000)->arenaHi != 0) {
            BI2DebugFlagHolder_803478E8 = *(u8 *)0x800030E8;
            BI2DebugFlag_803478E4 = &BI2DebugFlagHolder_803478E8;
            __PADSpec = *(u8 *)0x800030E9;
        }

        __DVDLongFileNameFlag = 1;
        OSSetArenaLo((BootInfo_803478E0->arenaLo == 0) ? &__ArenaLo :
                     BootInfo_803478E0->arenaLo);
        if (BootInfo_803478E0->arenaLo == 0 &&
            BI2DebugFlag_803478E4 != 0 && *BI2DebugFlag_803478E4 < 2) {
            debugArenaLo = (void *)(((u32)_stack_addr + 0x1F) & 0xFFFFFFE0);
            OSSetArenaLo(debugArenaLo);
        }
        OSSetArenaHi((BootInfo_803478E0->arenaHi == 0) ? &__ArenaHi :
                     BootInfo_803478E0->arenaHi);

        OSExceptionInit_80231FD4();
        __OSInitSystemCall();
        OSInitAlarm();
        __OSModuleInit();
        __OSInterruptInit();
        __OSSetInterruptHandler(0x16, __OSResetSWInterruptHandler);
        __OSContextInit();
        __OSCacheInit();
        EXIInit();
        SIInit();
        __OSInitSram();
        __OSThreadInit();
        __OSInitAudioSystem();
        PPCMthid2(PPCMfhid2() & 0xBFFFFFFF);
        if (__OSInIPL == 0) {
            __OSInitMemoryProtection();
        }

        OSReport(strings + 0x44);
        OSReport(strings + 0x64, strings + 0x7C, strings + 0x88);
        OSReport(strings + 0x94);

        if (BootInfo_803478E0 == 0 ||
            (inputConsoleType = BootInfo_803478E0->consoleType) == 0) {
            inputConsoleType = OS_CONSOLE_ARTHUR;
        } else {
            inputConsoleType = BootInfo_803478E0->consoleType;
        }

        switch (inputConsoleType & HI_MASK) {
        case OS_CONSOLE_RETAIL:
            OSReport(strings + 0xA4, inputConsoleType);
            break;
        default:
            switch (inputConsoleType & LO_MASK) {
            case OS_CONSOLE_EMULATOR:
                OSReport(strings + 0xB0);
                break;
            case OS_CONSOLE_PC_EMULATOR:
                OSReport(strings + 0xC0);
                break;
            case OS_CONSOLE_ARTHUR:
                OSReport(strings + 0xD0);
                break;
            case OS_CONSOLE_MINNOW:
                OSReport(strings + 0xE0);
                break;
            default:
                tdev = (u32)inputConsoleType & LO_MASK;
                OSReport(strings + 0xF0, tdev - 3, inputConsoleType);
                break;
            }
            break;
        }

        OSReport(strings + 0x10C,
                 BootInfo_803478E0->memorySize >> 0x14);
        OSReport(strings + 0x11C, OSGetArenaLo(), OSGetArenaHi());
        OSRegisterVersion(__OSVersion);

        if (BI2DebugFlag_803478E4 != 0 && *BI2DebugFlag_803478E4 >= 2) {
            EnableMetroTRKInterrupts();
        }

        ClearArena_80231AF8();
        OSEnableInterrupts();
        if (__OSInIPL == 0) {
            DVDInit();
            if (__OSIsGcam != 0) {
                *(volatile unsigned short *)0x800030E6 = 0x9000;
                return;
            }
            DCInvalidateRange(&DriveInfo_803171E0.info,
                              sizeof(DriveInfo_803171E0.info));
            DVDInquiryAsync(&DriveInfo_803171E0.block,
                            &DriveInfo_803171E0.info,
                            InquiryCallback_80231C20);
        }
    }
}
#pragma opt_propagation reset
