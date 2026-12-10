typedef unsigned char u8;
typedef unsigned int u32;

extern u8 lbl_80318360[];

int EXISelect(int channel, int device, int freq);
int EXIDeselect(int channel);
void *memset(void *dest, int value, unsigned long n);
int fn_80263884(int channel, void *buffer, u32 length, int mode);

int fn_80245D34(int channel, u32 address, void *buffer, u32 length, int raw_mode) {
    u8 *record = lbl_80318360 + channel * 0x110;
    u8 command[5];
    int failed;
    int ok;

    if (EXISelect(channel, 0, 4) == 0) {
        return -3;
    }

    address &= 0xFFFFF000;
    memset(command, 0, 5);
    command[0] = 0x52;

    if (raw_mode == 0) {
        command[1] = (address >> 29) & 3;
        command[2] = (address >> 21) & 0xFF;
        command[3] = (address >> 19) & 3;
        command[4] = (address >> 12) & 0x7F;
    } else {
        command[1] = address >> 24;
        command[2] = (address >> 16) & 0xFF;
    }

    ok = fn_80263884(channel, command, 5, 1);
    failed = (int)!ok;

    ok = fn_80263884(channel, (char *)*(void **)(record + 0x80) + 0x200, *(u32 *)(record + 0x14), 1);
    failed |= (int)!ok;

    ok = fn_80263884(channel, buffer, length, 0);
    failed |= (int)!ok;

    ok = EXIDeselect(channel);
    failed |= (int)!ok;

    if (failed != 0) {
        return -3;
    }
    return 0;
}
