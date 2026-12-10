typedef unsigned char u8;
typedef unsigned int u32;

extern u32 lbl_8032B148[][16];

u32 fn_8026A888(u8 *arg0) {
    u32 slot = arg0[0x122];
    u32 row_index = 8;
    u32 *row;

    if (slot != 0xff) {
        row_index = slot;
    }

    row = lbl_8032B148[row_index];
    return row[arg0[0x123]];
}
