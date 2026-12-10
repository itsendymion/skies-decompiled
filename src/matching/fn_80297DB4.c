typedef signed int s32;

typedef struct {
    s32 field_0;
    s32 field_4;
    char pad_8[0x8];
    s32 field_10;
    s32 field_14;
} WordQuadSlots;

void render_texture_fill_descriptor(WordQuadSlots *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    arg0->field_0 = arg1;
    arg0->field_10 = arg3;
    arg0->field_14 = arg4;
    arg0->field_4 = arg2;
}
