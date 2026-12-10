typedef unsigned char u8;
typedef unsigned int u32;

extern u8 lbl_80347DC6;
extern u8 lbl_80347DC7;
extern u32 lbl_80347D90;

extern void fn_80283478(void);
extern void fn_802854DC(void);
extern u32 fn_802851E0(void (*arg0)(void), void *arg1, u32 *arg2);
extern u32 fn_8027C028(u8 arg0, u8 arg1, u8 arg2);
extern u32 fn_8028532C(u32 arg0);
extern void fn_8028550C(void);
extern void fn_802852A8(void);

int fn_802835CC(u32 *arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 enabled;

    fn_802854DC();
    lbl_80347DC7 = 0;
    lbl_80347DC6 = 0;
    lbl_80347D90 = 0;

    if (fn_802851E0(fn_80283478, (void *)arg3, arg0) != 0) {
        enabled = arg3 & 1;
        if (fn_8027C028((u8)arg1, (u8)arg2, enabled) != 0) {
            if (fn_8028532C(arg3) != 0) {
                fn_8028550C();
                fn_802852A8();
                return 0;
            }
        }
    }

    return -1;
}
