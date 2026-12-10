typedef unsigned char u8;

extern u8 lbl_80318360[];

void fn_8024580C(void* arg0) {
    void* value;
    u8* base = lbl_80318360;

    if (arg0 != 0) {
        value = arg0;
    } else {
        value = base + 0x220;
    }

    *(void**)(base + 0x10C) = value;

    *(void**)(base + 0x21C) = arg0 != 0 ? arg0 : base + 0x220;
}
