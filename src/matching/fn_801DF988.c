typedef signed int s32;
typedef unsigned short u16;
typedef float f32;

typedef struct VertexSetBuildObject {
    u16 field_00;
    u16 field_02;
    f32 field_04;
    f32 field_08;
    f32 field_0C;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    f32 field_2C;
    f32 field_30;
    f32 field_34;
    f32 field_38;
    f32 field_3C;
    f32 field_40;
    f32 field_44;
    void *field_48;
    void *field_4C;
} VertexSetBuildObject;

static const f32 lbl_8034BF28 = 0.0f;
static const f32 lbl_8034BF2C = -32768.0f;
static const f32 lbl_8034BF30 = 1.0f;
static const f32 lbl_8034BF34 = 0.25f;
static const f32 lbl_8034BF38 = 45.0f;
static const f32 lbl_8034BF3C = 32768.0f;

extern void vertex_set_fill_from_tree(void *arg0, void **arg1, void *arg2);
extern void vertex_set_count(void *arg0, s32 *arg1, s32 *arg2);
extern void *arena_allocate_tracked(s32 size);

void *vertex_set_build(void *arg0) {
    s32 index;
    s32 count;
    void *cursor;
    VertexSetBuildObject *object;

    count = 0;
    index = 0;
    vertex_set_count(arg0, &index, &count);

    if (count == 0) {
        return 0;
    }

    object = arena_allocate_tracked(sizeof(VertexSetBuildObject) + index * 0xC + count * 0x1C);
    if (object != 0) {
        void *base;
        s32 temp;
        f32 var_f0;
        f32 var_f1;
        f32 var_f2;
        f32 var_f3;
        f32 var_f4;
        f32 var_f5;

        base = (void *)((char *)object + 0x50);
        cursor = base;
        temp = index;
        object->field_02 = temp;
        object->field_48 = arg0;
        object->field_4C = cursor;
        vertex_set_fill_from_tree(arg0, &cursor, (void *)((char *)base + temp * 0xC));

        var_f5 = lbl_8034BF28;
        var_f4 = lbl_8034BF2C;
        var_f3 = lbl_8034BF30;
        var_f2 = lbl_8034BF34;
        var_f1 = lbl_8034BF38;
        var_f0 = lbl_8034BF3C;
        object->field_00 = 0;
        object->field_0C = var_f5;
        object->field_04 = var_f5;
        object->field_08 = var_f4;
        object->field_18 = var_f5;
        object->field_10 = var_f5;
        object->field_14 = var_f3;
        object->field_1C = var_f5;
        object->field_20 = var_f2;
        object->field_24 = var_f1;
        object->field_28 = var_f3;
        object->field_34 = var_f4;
        object->field_30 = var_f4;
        object->field_2C = var_f4;
        object->field_40 = var_f0;
        object->field_3C = var_f0;
        object->field_38 = var_f0;
        object->field_44 = var_f5;
    }

    return object;
}
