typedef unsigned char u8;

extern u8 lbl_80318360[];

void fn_80238354(void* arg0);

void fn_802448E8(int index) {
    fn_80238354(lbl_80318360 + index * 0x110 + 0x8C);
}
