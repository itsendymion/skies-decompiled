typedef unsigned char u8;
typedef unsigned int u32;

extern u8 lbl_80318360[];
u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 enabled);
void fn_80238268(void *arg);

int fn_80245AE0(int index) {
    u8 *record = lbl_80318360 + index * 0x110;
    int result;
    int status;
    u32 enabled;

    enabled = OSDisableInterrupts();
    goto check_status;
wait_again:
    fn_80238268(record + 0x8c);
check_status:
    if (index < 0 || index >= 2) {
        status = -0x80;
    } else {
        status = *(int *)(record + 0x4);
    }
    result = status;
    if (result == -1) {
        goto wait_again;
    }
    OSRestoreInterrupts(enabled);
    return result;
}
