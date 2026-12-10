typedef signed int s32;

typedef struct {
    s32 field_0;
    s32 field_4;
    s32 field_8;
} WordTriple;

void render_texture_fill_name(WordTriple *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->field_0 = arg1;
    arg0->field_4 = arg3;
    arg0->field_8 = arg2;
}
