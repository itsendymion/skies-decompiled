typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

extern u32 lbl_80347C28;
extern s32 lbl_80347C2C;
extern u8 lbl_80347C34;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern void fn_80262F8C(u32 *out);
extern void fn_802631F0(u32 *out);

u32 DBQueryData(void) {
    u32 enabled;
    u32 command;

    lbl_80347C34 = 0;

    if (lbl_80347C2C == 0) {
        enabled = OSDisableInterrupts();
        fn_80262F8C(&command);

        if ((command & 1) != 0) {
            fn_802631F0(&command);
            command &= 0x1FFFFFFF;

            if ((command & 0x1F000000) == 0x1F000000) {
                lbl_80347C28 = command;
                lbl_80347C2C = command & 0x7FFF;
                lbl_80347C34 = 1;
            }
        }

        OSRestoreInterrupts(enabled);
    }

    return lbl_80347C2C;
}
