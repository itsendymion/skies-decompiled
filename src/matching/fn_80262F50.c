typedef signed int s32;
typedef unsigned char u8;

extern void (*lbl_80347C20)(s32 status);
extern u8 lbl_80347C34;

void fn_80262F50(void) {
    lbl_80347C34 = 1;

    if (lbl_80347C20 != 0) {
        lbl_80347C20(0);
    }
}
