typedef unsigned char u8;

extern u8 lbl_802FC1A8[0x100];

int fn_8025BD6C(int character) {
    if (character == -1) {
        return -1;
    }
    return lbl_802FC1A8[(u8)character];
}
