typedef unsigned char u8;
typedef unsigned int u32;

extern u32 lbl_802FAC28[];

u8 ErrorCode2Num_8023D558(u32 errorCode)
{
    u32 i;

    for (i = 0; i < 18; i++) {
        if (errorCode == lbl_802FAC28[i]) {
            return i;
        }
    }

    if (errorCode >= 0x00100000 && errorCode <= 0x00100008) {
        return 17;
    }

    return 29;
}
