extern void *lbl_80347A74;

extern unsigned int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(unsigned int enabled);

void *fn_8023DC88(void *value) {
    void *old = lbl_80347A74;
    unsigned int enabled = OSDisableInterrupts();

    lbl_80347A74 = value;
    OSRestoreInterrupts(enabled);
    return old;
}
