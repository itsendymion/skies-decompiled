typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct SearchRecord SearchRecord;
typedef s32 (*SearchCompare)(SearchRecord *, SearchRecord *);

struct SearchRecord {
    u32 field_0;
    u16 field_4;
};

extern SearchRecord *lbl_80347CE0;
extern SearchRecord lbl_80347CE4;
extern u16 lbl_80347D10;
extern SearchRecord lbl_8032F430[];

extern s32 fn_80273964(SearchRecord *arg0, SearchRecord *arg1);
extern SearchRecord *fn_80283374(
    SearchRecord *key,
    SearchRecord *base,
    u16 count,
    u32 size,
    SearchCompare compare);

u32 fn_80273974(u16 arg0) {
    SearchRecord *base = lbl_8032F430;
    SearchCompare compare = fn_80273964;
    SearchRecord *key = &lbl_80347CE4;
    SearchRecord *result;

    key->field_4 = arg0;
    result = fn_80283374(key, base, lbl_80347D10, 8, compare);
    lbl_80347CE0 = result;

    if (result != 0) {
        return result->field_0;
    }

    return 0;
}
