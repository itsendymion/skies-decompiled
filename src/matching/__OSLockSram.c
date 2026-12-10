typedef struct SramControlBlock {
    unsigned char data[0x44];
    int interruptsEnabled;
    int locked;
} SramControlBlock;

extern SramControlBlock Scb_80317580;
extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int enabled);

void *__OSLockSram(void) {
    SramControlBlock *control = &Scb_80317580;
    int enabled = OSDisableInterrupts();
    int *locked = &control->locked;

    if (*locked != 0) {
        OSRestoreInterrupts(enabled);
        control = 0;
    } else {
        control->interruptsEnabled = enabled;
        *locked = 1;
    }

    return control;
}
