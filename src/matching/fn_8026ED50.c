typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[4];
    u32 key;
    u8 pad8[4];
    u8 active;
    u8 padD[0x57];
} Entry8026ED50;

extern Entry8026ED50 lbl_8032C730[64];

s32 fn_8026ED50(u32 arg0) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (lbl_8032C730[i].active && arg0 == lbl_8032C730[i].key) {
            return i;
        }
    }

    return -1;
}
