typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct MarkerFrameDrawSmallTwinObject {
    f32 value_00;
    s16 value_04;
    s16 value_06;
    f32 value_08;
    f32 value_0C;
} MarkerFrameDrawSmallTwinObject;

extern void *field_menu_sprites0;
extern void *field_menu_sprites2;
extern void *field_menu_sprites3;

extern const f32 lbl_80349028;
extern const f32 lbl_8034902C;
extern const f32 lbl_80349030;
extern const f32 lbl_80349034;
extern const double lbl_80349038;

extern u8 *sprite_file_find_group(void *table, u32 index);
extern void sprite_group_draw_quads_state2_default(void *arg0, void *arg1, void *arg2, void *arg3,
                        f32 value0, f32 value1, f32 value2, f32 value3);
extern void sprite_group_emit_menu_fourth(void *arg0, void *arg1, void *arg2,
                        f32 value0, f32 value1, f32 value2, f32 value3);

f32 marker_frame_draw_small_twin(MarkerFrameDrawSmallTwinObject *object)
{
    u8 *resource;
    f32 value;

    value = object->value_00;

    resource = sprite_file_find_group(field_menu_sprites2, 0x51);
    *(f32 *)(resource + 0x14) = (f32)object->value_04;
    *(f32 *)(resource + 0x18) = (f32)object->value_06;
    sprite_group_draw_quads_state2_default(resource, (void *)0, (void *)0, (void *)1,
                value, lbl_80349028, object->value_0C, object->value_08);

    value += lbl_8034902C;
    resource = sprite_file_find_group(field_menu_sprites0, 7);
    *(f32 *)(resource + 0x14) = (f32)object->value_04;
    *(f32 *)(resource + 0x18) = (f32)object->value_06;
    sprite_group_draw_quads_state2_default(resource, (void *)0, (void *)0, (void *)0,
                value, lbl_80349028, object->value_0C, object->value_08);

    value += lbl_80349030;
    resource = sprite_file_find_group(field_menu_sprites2, 0x54);
    *(f32 *)(resource + 0x14) = (f32)object->value_04;
    *(f32 *)(resource + 0x18) = (f32)object->value_06;
    sprite_group_draw_quads_state2_default(resource, (void *)0, (void *)0, (void *)1,
                value, lbl_80349028, object->value_0C, object->value_08);

    value += lbl_80349034;
    resource = sprite_file_find_group(field_menu_sprites3, 0x47);
    *(f32 *)(resource + 0x14) = (f32)object->value_04;
    *(f32 *)(resource + 0x18) = (f32)object->value_06;
    sprite_group_emit_menu_fourth(resource, (void *)0, (void *)0,
                value, lbl_80349028, object->value_0C, object->value_08);

    value += lbl_80349034;
    return value;
}
