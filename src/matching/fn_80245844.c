typedef unsigned char u8;
typedef unsigned int u32;

extern u8 lbl_80318360[];

u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 enabled);

int fn_80245844(int index, void** out_record) {
    int result;
    u8* record = lbl_80318360 + index * 0x110;
    u32 enabled;

    if (index < 0 || index >= 2 || *(void**)(record + 0x10C) == 0) {
        return -0x80;
    }

    enabled = OSDisableInterrupts();

    if (*(int*)(record + 0x0) == 0) {
        result = -3;
    } else if (*(int*)(record + 0x4) == -1) {
        result = -1;
    } else {
        *(int*)(record + 0x4) = -1;
        *(int*)(record + 0xD0) = 0;
        result = 0;
        *out_record = record;
    }

    OSRestoreInterrupts(enabled);

    return result;
}
