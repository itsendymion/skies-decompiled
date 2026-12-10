typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801DE504Inner {
    void *field_00;
    u32 count_04;
} Fn801DE504Inner;

typedef struct Fn801DE504Root {
    u8 *base_00;
} Fn801DE504Root;

typedef struct Fn801DE504Resource {
    void *data_00;
    u32 count_04;
} Fn801DE504Resource;

typedef struct Fn801DE504Selection {
    void *handle;
    s32 count;
} Fn801DE504Selection;

typedef struct Fn801DE504Entry {
    s16 x_00;
    s16 y_02;
    u32 resource_04;
} Fn801DE504Entry;

typedef struct Fn801DE504Object {
    void *resource_00;
    void *handle_04;
    Fn801DE504Inner *inner_08;
    void *field_0C;
    Fn801DE504Root *root_10;
    Fn801DE504Entry *entries_14;
    s16 limit_18;
    s16 current_1A;
} Fn801DE504Object;

extern void texcoord_table_apply(void *resource, s16 x, s16 y);
extern void fn_8024DA8C(void);
extern void render_texture_select_list(void *resource);
extern void model_draw_with_motions(s32 kind, void *handle, f32 amount, void *value0, void *value1);

void texture_slot_draw_model_with_motion(s32 kind, Fn801DE504Object *object, f32 amount, s32 index, void *value) {
    Fn801DE504Entry *entry;
    Fn801DE504Inner *inner = object->inner_08;
    Fn801DE504Root *root = object->root_10;
    s16 frame = (s16)index;
    Fn801DE504Resource resource;
    Fn801DE504Selection selection;

    resource.count_04 = inner->count_04;

    if (frame >= object->limit_18) {
        index = 0;
    }

    if (object->resource_00 != 0) {
        selection.handle = object->handle_04;
        entry = &object->entries_14[(s16)index];
        selection.count = (s32)entry->resource_04;
        if ((s16)index != object->current_1A) {
            object->current_1A = (s16)index;
            texcoord_table_apply(object->resource_00, entry->x_00, entry->y_02);
        }
    } else if (object->field_0C == 0) {
        selection.handle = object->handle_04;
        selection.count = inner->count_04 * (s16)index;
    }

    fn_8024DA8C();
    resource.data_00 = root->base_00 + selection.count * 0x0C;
    render_texture_select_list(&resource);
    model_draw_with_motions(kind, selection.handle, amount, value, 0);
}
