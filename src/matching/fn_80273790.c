typedef signed int s32;
typedef unsigned short u16;

typedef struct {
    unsigned char pad[4];
    u16 field_4;
} HalfwordRecord;

s32 fn_80273790(HalfwordRecord *arg0, HalfwordRecord *arg1) {
    u16 right = arg1->field_4;
    u16 left = arg0->field_4;
    return left - right;
}
