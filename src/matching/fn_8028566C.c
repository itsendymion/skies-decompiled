typedef struct {
    unsigned char pad_000[0x1c4];
    unsigned char field_1c4;
    unsigned char pad_1c5[3];
    float field_1c8;
    float field_1cc;
    float field_1d0;
    float field_1d4;
    float field_1d8;
    float field_1dc;
} Struct8028566C;

extern void fn_80285C34(Struct8028566C *arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6);

int fn_8028566C(Struct8028566C *arg0) {
    arg0->field_1c4 = 1;
    fn_80285C34(
        arg0,
        arg0->field_1c8,
        arg0->field_1d0,
        arg0->field_1cc,
        arg0->field_1d4,
        arg0->field_1d8,
        arg0->field_1dc);
    arg0->field_1c4 = 0;
    return 1;
}
