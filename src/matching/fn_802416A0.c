extern void *lbl_80347AE4;

extern unsigned int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(unsigned int enabled);

void *fn_802416A0(void *value) {
    void *old = lbl_80347AE4;
    unsigned int enabled = OSDisableInterrupts();

    lbl_80347AE4 = value;
    OSRestoreInterrupts(enabled);
    return old;
}
