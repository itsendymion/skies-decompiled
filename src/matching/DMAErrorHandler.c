typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct OSContext {
    u8 pad[0x19C];
    u32 srr1;
} OSContext;

extern char DMAErrorStrings_802F9680[] : 0x802F9680;

extern u32 PPCMfhid2(void);
extern void PPCMthid2(u32 value);
extern void OSReport(const char *format, ...);
extern void OSDumpContext(OSContext *context);
extern void PPCHalt(void);

void DMAErrorHandler(s32 error, OSContext *context, ...)
{
    char *strings = DMAErrorStrings_802F9680;
    u32 hid2 = PPCMfhid2();

    OSReport(strings + 0x2C);
    OSReport(strings + 0x44, hid2, context->srr1);
    if (!(hid2 & 0x00F00000) || !(context->srr1 & 0x00200000)) {
        OSReport(strings + 0x60);
        OSDumpContext(context);
        PPCHalt();
    }

    OSReport(strings + 0x90);
    OSReport(strings + 0xCC);

    if (hid2 & 0x00800000) {
        OSReport(strings + 0x104);
    }
    if (hid2 & 0x00400000) {
        OSReport(strings + 0x144);
    }
    if (hid2 & 0x00200000) {
        OSReport(strings + 0x170);
    }
    if (hid2 & 0x00100000) {
        OSReport(strings + 0x190);
    }

    PPCMthid2(hid2);
}
