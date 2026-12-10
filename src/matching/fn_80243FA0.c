typedef unsigned int u32;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern void fn_802447B0(void* arg0);
extern void fn_80244624(void* arg0);

extern void* lbl_80347B80;

typedef struct Fn80243FA0Record {
    u32 field_0;
    char pad4[0x4];
    u32 field_8;
} Fn80243FA0Record;

Fn80243FA0Record* fn_80243FA0(Fn80243FA0Record* arg0) {
    u32 enabled;

    enabled = OSDisableInterrupts();
    fn_802447B0(arg0);
    arg0->field_0 = 0;
    arg0->field_8 = 1;
    OSRestoreInterrupts(enabled);

    if (arg0 == lbl_80347B80) {
        fn_80244624(arg0);
    }

    return arg0;
}
