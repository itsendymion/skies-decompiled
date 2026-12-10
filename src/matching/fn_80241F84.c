extern void *lbl_80347B20;

extern unsigned int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(unsigned int enabled);

void *fn_80241F84(void *value) {
    void *old = lbl_80347B20;
    unsigned int enabled = OSDisableInterrupts();

    lbl_80347B20 = value;
    OSRestoreInterrupts(enabled);
    return old;
}
