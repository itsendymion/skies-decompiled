typedef signed int s32;
typedef unsigned int u32;
typedef int BOOL;

typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCommandCallback)(s32 result, DVDCommandBlock *block);
typedef void (*DVDLowCallback)(u32 interruptType);

struct DVDCommandBlock {
    DVDCommandBlock *next;
    DVDCommandBlock *previous;
    u32 command;
    s32 state;
    u32 offset;
    u32 length;
    void *address;
    u32 currentTransferSize;
    u32 transferredSize;
    void *id;
    DVDCommandCallback callback;
    void *userData;
};

extern volatile u32 lbl_80347A20;
extern DVDCommandCallback lbl_80347A24;
extern volatile u32 ResumeFromHere_80347A28;

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL enabled);
extern void fn_8023A408(void);
extern DVDLowCallback fn_8023A41C(void);
extern void fn_8023D4F8(DVDCommandBlock *block);
extern void cbForStateMotorStopped_8023BC64(u32 interruptType);
extern void stateReady_8023BD48(void);

BOOL fn_8023CE18(DVDCommandBlock *block, DVDCommandCallback callback)
{
    BOOL enabled;
    DVDLowCallback oldCallback;

    enabled = OSDisableInterrupts();

    switch (block->state) {
    case -1:
    case 0:
    case 10:
        if (callback != 0) {
            callback(0, block);
        }
        break;

    case 1:
        if (lbl_80347A20) {
            OSRestoreInterrupts(enabled);
            return 0;
        }

        lbl_80347A20 = 1;
        lbl_80347A24 = callback;
        if (block->command == 4 || block->command == 1) {
            fn_8023A408();
        }
        break;

    case 2:
        fn_8023D4F8(block);
        block->state = 10;
        if (block->callback != 0) {
            block->callback(-3, block);
        }
        if (callback != 0) {
            callback(0, block);
        }
        break;

    case 3:
        switch (block->command) {
        case 5:
        case 4:
        case 13:
        case 15:
            if (callback != 0) {
                callback(0, block);
            }
            break;
        default:
            if (lbl_80347A20) {
                OSRestoreInterrupts(enabled);
                return 0;
            }
            lbl_80347A20 = 1;
            lbl_80347A24 = callback;
            break;
        }
        break;

    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
        oldCallback = fn_8023A41C();
        if (oldCallback != cbForStateMotorStopped_8023BC64) {
            OSRestoreInterrupts(enabled);
            return 0;
        }

        if (block->state == 4) {
            ResumeFromHere_80347A28 = 3;
        }
        if (block->state == 5) {
            ResumeFromHere_80347A28 = 4;
        }
        if (block->state == 6) {
            ResumeFromHere_80347A28 = 1;
        }
        if (block->state == 11) {
            ResumeFromHere_80347A28 = 2;
        }
        if (block->state == 7) {
            ResumeFromHere_80347A28 = 7;
        }

        block->state = 10;
        if (block->callback != 0) {
            block->callback(-3, block);
        }
        if (callback != 0) {
            callback(0, block);
        }
        stateReady_8023BD48();
        break;
    }

    OSRestoreInterrupts(enabled);
    return 1;
}
