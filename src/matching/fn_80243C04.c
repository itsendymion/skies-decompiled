typedef unsigned int u32;

extern const char *lbl_80346918;
extern u32 lbl_80347B40;
extern u32 lbl_80347B48;
extern u32 lbl_80347B50;
extern u32 lbl_80347B54;
extern u32 lbl_80347B58;
extern u32 lbl_80347B5C;
extern u32 lbl_80347B60;
extern int lbl_80347B64;

extern void OSRegisterVersion(const char *version);
extern void fn_80241F84(void (*callback)(void));
extern void fn_80243B38(void);

void fn_80243C04(void) {
    if (lbl_80347B64 != 1) {
        OSRegisterVersion(lbl_80346918);

        lbl_80347B48 = 0;
        lbl_80347B40 = 0;
        lbl_80347B60 = 0x1000;

        fn_80241F84(fn_80243B38);

        lbl_80347B50 = 0;
        lbl_80347B54 = 0;
        lbl_80347B58 = 0;
        lbl_80347B5C = 0;
        lbl_80347B64 = 1;
    }
}
