typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 field_0;
    u32 field_4;
    u32 field_8;
} Struct80285610Args;

typedef struct {
    unsigned char pad_000[0x1c4];
    unsigned char field_1c4;
} Struct80285610State;

extern void fn_802864E4(u32 arg0, u32 arg1, u32 arg2, Struct80285610State *arg3);

void fn_80285610(u8 arg0, Struct80285610Args *arg1, Struct80285610State *arg2) {
    switch (arg0) {
    case 0:
        if (arg2->field_1c4 == 0) {
            fn_802864E4(arg1->field_0, arg1->field_4, arg1->field_8, arg2);
        }
        break;
    case 1:
        break;
    default:
        break;
    }
}
