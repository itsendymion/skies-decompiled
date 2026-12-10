typedef unsigned char u8;

extern u8 lbl_80318360[];

int fn_80245960(int index) {
    if (index < 0 || index >= 2) {
        return -0x80;
    }

    return *(int*)(lbl_80318360 + index * 0x110 + 0x4);
}
