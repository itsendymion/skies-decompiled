typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn80284F94Entry {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
} Fn80284F94Entry;

extern Fn80284F94Entry lbl_80342780[];

u32 fn_80284F94(u8 index, u32 *value_out) {
    if (value_out != 0) {
        *value_out = lbl_80342780[index].field_08;
    }
    return lbl_80342780[index].field_04;
}
