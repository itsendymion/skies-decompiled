typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct TextureSlotDrawModelWithMotionInner {
    void *field_00;
    u32 count_04;
} TextureSlotDrawModelWithMotionInner;

typedef struct TextureSlotDrawModelWithMotionRoot {
    u8 *base_00;
} TextureSlotDrawModelWithMotionRoot;

typedef struct TextureSlotDrawModelWithMotionResource {
    void *data_00;
    u32 count_04;
} TextureSlotDrawModelWithMotionResource;

typedef struct TextureSlotDrawModelWithMotionSelection {
    void *handle;
    s32 count;
} TextureSlotDrawModelWithMotionSelection;

typedef struct TextureSlotDrawModelWithMotionEntry {
    s16 x_00;
    s16 y_02;
    u32 resource_04;
} TextureSlotDrawModelWithMotionEntry;

typedef struct TextureSlotDrawModelWithMotionObject {
    void *resource_00;
    void *handle_04;
    TextureSlotDrawModelWithMotionInner *inner_08;
    void *field_0C;
    TextureSlotDrawModelWithMotionRoot *root_10;
    TextureSlotDrawModelWithMotionEntry *entries_14;
    s16 limit_18;
    s16 current_1A;
} TextureSlotDrawModelWithMotionObject;

extern void texcoord_table_apply(void *resource, s16 x, s16 y);
extern void fn_8024DA8C(void);
extern void render_texture_select_list(void *resource);
extern void model_draw_with_motions(s32 kind, void *handle, f32 amount, void *value0, void *value1);

void texture_slot_draw_model_with_motion(s32 kind, TextureSlotDrawModelWithMotionObject *object, f32 amount, s32 index, void *value) {
    TextureSlotDrawModelWithMotionEntry *entry;
    TextureSlotDrawModelWithMotionInner *inner = object->inner_08;
    TextureSlotDrawModelWithMotionRoot *root = object->root_10;
    s16 frame = (s16)index;
    TextureSlotDrawModelWithMotionResource resource;
    TextureSlotDrawModelWithMotionSelection selection;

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
