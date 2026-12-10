typedef unsigned char u8;
typedef signed int s32;

typedef struct DBCommTable {
    void *initialize_func;
    void *initinterrupts_func;
    void *peek_func;
    void *read_func;
    s32 (*write_func)(const void *buffer, unsigned int length);
} DBCommTable;

extern s32 lbl_8031AFE0;
extern u8 lbl_8031C0FC[];
extern DBCommTable gDBCommTable;

static inline s32 TRKWriteUARTN(const void *bytes, unsigned int length) {
    s32 write_error = gDBCommTable.write_func(bytes, length);
    return write_error == 0 ? 0 : -1;
}

s32 fn_80259BC4(void) {
    s32 result = 0;

    while (lbl_8031AFE0 < 0x800) {
        lbl_8031C0FC[lbl_8031AFE0] = 0;
        lbl_8031AFE0++;
    }
    if (lbl_8031AFE0 != 0) {
        result = TRKWriteUARTN(lbl_8031C0FC, lbl_8031AFE0);
        lbl_8031AFE0 = 0;
    }
    return result;
}
