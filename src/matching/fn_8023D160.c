typedef unsigned int u32;

typedef struct DVDCommandBlock {
    char pad_00[0xC];
    int state;
} DVDCommandBlock;

typedef struct DVDInterface {
    u32 pad_00;
    u32 status_04;
} DVDInterface;

extern DVDCommandBlock *executing_80347A00;
extern DVDCommandBlock DummyCommandBlock_803180E0;
extern int PausingFlag_80347A10;
extern int FatalErrorFlag_80347A18;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

extern volatile DVDInterface dvdRegs : 0xCC006000;

int fn_8023D160(void) {
    int result;
    int status;
    u32 enabled = OSDisableInterrupts();

    if (FatalErrorFlag_80347A18 != 0) {
        status = -1;
    } else if (PausingFlag_80347A10 != 0) {
        status = 8;
    } else if (executing_80347A00 == 0) {
        status = 0;
    } else if (executing_80347A00 == &DummyCommandBlock_803180E0) {
        status = 0;
    } else {
        status = executing_80347A00->state;
    }

    switch (status) {
        case 1:
        case 2:
        case 9:
        case 10:
            result = 1;
            break;
        case -1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 11:
            result = 0;
            break;
        case 0:
        case 8: {
            u32 statusReg = dvdRegs.status_04;
            if (((statusReg >> 2) & 1) != 0 || (statusReg & 1) != 0) {
                result = 0;
            } else {
                result = 1;
            }
            break;
        }
    }

    OSRestoreInterrupts(enabled);
    return result;
}
