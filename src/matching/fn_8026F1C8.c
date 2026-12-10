typedef unsigned char u8;
typedef unsigned int u32;

extern u32 lbl_80347CAC;

void fn_8026F1C8(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
    u32 flags;

    arg0[0x5e] = arg2;
    arg0[0x5f] = arg3;

    flags = lbl_80347CAC;
    if (flags & 1) {
        arg2 = 0x40;
        arg3 = 0;
    } else if (!(flags & 2)) {
        arg3 = 0;
    }

    arg0[0x59] = arg1;
    arg0[0x5a] = arg2;
    arg0[0x5b] = arg3;
    arg0[0x5c] = arg4;
    arg0[0x5d] = arg5;
}
