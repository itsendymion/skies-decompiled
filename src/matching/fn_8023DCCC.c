extern void *lbl_80347A78;

extern unsigned int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(unsigned int enabled);

void *fn_8023DCCC(void *value) {
    void *old = lbl_80347A78;
    unsigned int enabled = OSDisableInterrupts();

    lbl_80347A78 = value;
    OSRestoreInterrupts(enabled);
    return old;
}
