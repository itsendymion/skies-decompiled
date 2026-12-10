typedef unsigned int u32;

extern char lbl_802FA958[];
extern void OSReport(const char *format, ...);
extern void OSDumpContext(void *context);
extern void PPCHalt(void);

void fn_80238A3C(void) {
    u32 *physicalContextAddress = (u32 *)0xC0;
    void *context = (void *)(*physicalContextAddress + 0x80000000);

    OSReport(lbl_802FA958);
    OSDumpContext(context);
    PPCHalt();
}
