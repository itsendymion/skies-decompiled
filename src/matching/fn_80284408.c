typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn80284408Record {
    u8 pad0[0xe8];
    s32 value;
    u8 active;
    u8 paded[0x7];
} Fn80284408Record;

extern Fn80284408Record *lbl_80347D8C;

s32 fn_80284408(s32 arg0) {
    Fn80284408Record *record = &lbl_80347D8C[arg0];

    if (record->active == 0) {
        return -1;
    }
    return record->value;
}
