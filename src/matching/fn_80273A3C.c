typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct SearchRecord SearchRecord;
typedef s32 (*SearchCompare)(SearchRecord *, SearchRecord *);

struct SearchRecord {
    u32 field_0;
    u16 field_4;
    u16 field_6;
    unsigned char pad[4];
};

extern SearchRecord *lbl_80347CD0;
extern SearchRecord lbl_80338650;
extern u16 lbl_80347D0C;
extern SearchRecord lbl_8032E830[];

extern s32 fn_80273A2C(SearchRecord *arg0, SearchRecord *arg1);
extern SearchRecord *fn_80283374(
    SearchRecord *key,
    SearchRecord *base,
    u16 count,
    u32 size,
    SearchCompare compare);

u32 fn_80273A3C(u16 arg0, u16 *arg1) {
    SearchRecord *base = lbl_8032E830;
    SearchCompare compare = fn_80273A2C;
    SearchRecord *key = &lbl_80338650;
    SearchRecord *result;

    key->field_4 = arg0;
    result = fn_80283374(key, base, lbl_80347D0C, 0xC, compare);
    lbl_80347CD0 = result;

    if (result != 0) {
        *arg1 = result->field_6;
        return lbl_80347CD0->field_0;
    }

    return 0;
}
