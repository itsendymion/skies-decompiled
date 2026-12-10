typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct SearchRecord SearchRecord;
typedef s32 (*SearchCompare)(SearchRecord *, SearchRecord *);

struct SearchRecord {
    u32 field_0;
    u16 field_4;
};

extern SearchRecord *lbl_80347CD4;
extern SearchRecord lbl_80347CD8;
extern u16 lbl_80347D0E;
extern SearchRecord lbl_8032E030[];

extern s32 fn_80273964(SearchRecord *arg0, SearchRecord *arg1);
extern SearchRecord *fn_80283374(
    SearchRecord *key,
    SearchRecord *base,
    u16 count,
    u32 size,
    SearchCompare compare);

u32 fn_802739D0(u16 arg0) {
    SearchRecord *base = lbl_8032E030;
    SearchCompare compare = fn_80273964;
    SearchRecord *key = &lbl_80347CD8;
    SearchRecord *result;

    key->field_4 = arg0;
    result = fn_80283374(key, base, lbl_80347D0E, 8, compare);
    lbl_80347CD4 = result;

    if (result != 0) {
        return result->field_0;
    }

    return 0;
}
