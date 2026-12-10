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
} Struct802856C4;

extern void fn_80285728(Struct802856C4 *arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6);

void fn_802856C4(Struct802856C4 *arg0) {
    arg0->field_1c4 = 0;
    fn_80285728(
        arg0,
        arg0->field_1c8,
        arg0->field_1d0,
        arg0->field_1cc,
        arg0->field_1d4,
        arg0->field_1d8,
        arg0->field_1dc);
}
