typedef unsigned int u32;

extern u32 lbl_80347B60;

void fn_80243DD0(u32 value) {
    u32 low = value & 0x1F;

    if (low != 0) {
        lbl_80347B60 = value + (0x20 - low);
    } else {
        lbl_80347B60 = value;
    }
}
