typedef signed int s32;
typedef unsigned char u8;

extern u8 *lbl_80347D8C;

s32 fn_80284430(s32 arg0) {
    return lbl_80347D8C[arg0 * 0xf4 + 0xec] == 1;
}
