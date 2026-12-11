typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct TextObjectDrawChild {
    u8 pad_00[0x14];
    u32 mode_14;
} TextObjectDrawChild;

typedef struct TextObjectDrawObject {
    u8 pad_00[4];
    TextObjectDrawChild *child_04;
    u32 count_08;
    u8 pad_0C[8];
    f32 x_14;
    f32 y_18;
} TextObjectDrawObject;

typedef struct TextObjectDrawHolder {
    u8 pad_00[0x20];
    void *resource_20;
} TextObjectDrawHolder;

typedef struct TextObjectDrawOwner {
    u8 pad_00[4];
    TextObjectDrawHolder *holder_04;
} TextObjectDrawOwner;

extern TextObjectDrawOwner *worldmap_screen_model;
extern TextObjectDrawOwner *worldmap_screen_slot_model;
extern f32 worldmap_sprite_rotation;

extern void sprite_group_draw_quads_state2_default(TextObjectDrawObject *object, s32 arg1, u32 arg2, u32 flags, f32 value0, f32 value1,
                        f32 value2, f32 value3);
extern void sprite_group_emit_menu_fourth(TextObjectDrawObject *object, s32 arg1, u32 arg2, f32 value0, f32 value1,
                        f32 value2, f32 value3);
extern void sprite_group_forward_marker_draw(TextObjectDrawObject *object, s32 arg1, u32 arg2, u32 arg3, void *resource,
                        f32 value0, f32 value1, f32 value2, f32 value3);
extern void sprite_group_emit_to_ring_logo(TextObjectDrawObject *object, f32 value0, f32 value1, f32 value2, f32 value3,
                        s32 arg1, u32 arg2, f32 value4, f32 value5, void *resource);

f32 text_object_draw(f32 x, f32 y, f32 left, f32 width, f32 height, u16 flags,
                TextObjectDrawObject *object, u32 style, u32 mode)
{
    u32 saved;
    f32 scale;
    u32 inverted;

    saved = object->child_04->mode_14;
    if ((flags & 0x8000) != 0) {
        object->x_14 = x;
        object->y_18 = y;
    }
    if (mode != 0xFFFFFFFF) {
        object->child_04->mode_14 = mode;
    }
    if ((flags & 0x4000) != 0) {
        scale = worldmap_sprite_rotation;
    } else {
        scale = 0.0f;
    }
    inverted = ((flags >> 13) & 1) ^ 1;
    switch (flags & 0xFF) {
    case 0:
        sprite_group_draw_quads_state2_default(object, 0, style, inverted, left, scale, width, height);
        break;
    case 1:
        sprite_group_emit_menu_fourth(object, 0, style, left, scale, width, height);
        break;
    case 3:
        sprite_group_forward_marker_draw(object, 0, style, inverted, worldmap_screen_model->holder_04->resource_20,
                    left, scale, width, height);
        break;
    case 4:
        if (worldmap_screen_slot_model != 0) {
            sprite_group_emit_to_ring_logo(object, 1.0f, 1.0f, left, scale, 0, style, width, height,
                        worldmap_screen_slot_model->holder_04->resource_20);
        }
        break;
    default:
        sprite_group_emit_to_ring_logo(object, 1.0f, 1.0f, left, scale, 0, style, width, height,
                    worldmap_screen_model->holder_04->resource_20);
        break;
    }
    object->child_04->mode_14 = saved;
    return left + 0.05f * (f32)object->count_08;
}
