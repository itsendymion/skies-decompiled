typedef unsigned int u32;
typedef int s32;

extern s32 lbl_80347C38;
extern u32 lbl_80347C3C;
extern u32 lbl_80347C40;
extern u32 lbl_80347C44;
extern u32 OSGetConsoleType(void);

s32 fn_80264E10(u32 device_code)
{
    if ((lbl_80347C44 + 0x5A010000u) == 0x5A) {
        return 0;
    }
    if (!(OSGetConsoleType() & 0x10000000)) {
        lbl_80347C40 = 0;
        return 2;
    }
    lbl_80347C40 = 0xA5FF005A;
    lbl_80347C38 = 0;
    lbl_80347C3C = 1;
    return 0;
}
