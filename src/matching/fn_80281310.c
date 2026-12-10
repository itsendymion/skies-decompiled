typedef unsigned char u8;
typedef unsigned int u32;

extern u8 lbl_80347D9B;
extern u8 lbl_80347D9C;
extern u8 lbl_80347D9D;
extern u32 lbl_80347DA0;
extern u32 lbl_80347DA4;
extern u32 lbl_80347DA8;
extern u32 lbl_80347DAC;
extern u32 lbl_80347DB0;
extern u8 lbl_80347DB4;

void fn_80281310(u32 value) {
    lbl_80347DB0 = 0;
    lbl_80347DAC = 0;
    lbl_80347DA8 = 0;
    lbl_80347DA4 = 0;
    lbl_80347DA0 = 0;
    lbl_80347D9D = 1;
    lbl_80347D9C = 3;
    lbl_80347DB4 = 0;
    lbl_80347D9B = (value >> 1) & 1;
}
