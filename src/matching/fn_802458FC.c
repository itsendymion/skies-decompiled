typedef unsigned char u8;
typedef unsigned int u32;

u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 enabled);

int fn_802458FC(u8* record, int value) {
    u32 enabled = OSDisableInterrupts();

    if (*(int*)(record + 0x0) != 0) {
        *(int*)(record + 0x4) = value;
    } else if (*(int*)(record + 0x4) == -1) {
        *(int*)(record + 0x4) = value;
    }

    OSRestoreInterrupts(enabled);

    return value;
}
