typedef unsigned char u8;

extern int lbl_8031AFE0;
extern u8 lbl_8031C0FC[];

int fn_80259B9C(u8 value) {
    lbl_8031C0FC[lbl_8031AFE0++] = value;
    return 0;
}
