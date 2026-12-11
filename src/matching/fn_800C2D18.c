typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct DiscoveryBannerFrameDrawObject {
    f32 value_00;
    s16 value_04;
    s16 value_06;
    f32 value_08;
    f32 value_0C;
} DiscoveryBannerFrameDrawObject;

extern void *discovery_sprites_0;
extern void *discovery_sprites_1;

extern const double lbl_80349038;
extern const f32 lbl_80349028;
extern const f32 lbl_80349040;
extern const f32 lbl_80349044;

extern u8 *sprite_file_find_group(void *table, u32 index);
extern void field_sprite_group_queue(const void *source, s32 value,
                        f32 first, f32 second, f32 third);
extern void sprite_group_draw_quads_state_default(void *arg0, void *arg1, void *arg2, void *arg3,
                        f32 value0, f32 value1, f32 value2, f32 value3);
extern void sprite_group_emit_menu_second(void *arg0, void *arg1, void *arg2,
                        f32 value0, f32 value1, f32 value2, f32 value3);

/* Draws the three discovery banner frame pieces (HrsBin_Hakken tables
 * discovery_sprites_0 entries 1/3, discovery_sprites_1 entry 1) at the banner y/width,
 * advancing x by 0.01f/0.002f steps; returns the final x (discovery_banner_draw uses
 * it as the text scale). Fields: x, y, width, sx, sy. */
f32 discovery_banner_frame_draw(DiscoveryBannerFrameDrawObject *object)
{
    u8 *resource;
    f32 value;

    value = object->value_00;

    resource = sprite_file_find_group(discovery_sprites_0, 1);
    *(f32 *)(resource + 0x14) = (f32)object->value_04;
    *(f32 *)(resource + 0x18) = (f32)object->value_06;
    field_sprite_group_queue(resource, 1, value, object->value_0C, object->value_08);

    /* +0.01f */
    value += lbl_80349040;
    resource = sprite_file_find_group(discovery_sprites_0, 3);
    *(f32 *)(resource + 0x14) = (f32)object->value_04;
    *(f32 *)(resource + 0x18) = (f32)object->value_06;
    sprite_group_draw_quads_state_default(resource, (void *)0, (void *)0, (void *)1,
                value, lbl_80349028, object->value_0C, object->value_08);

    value += lbl_80349040;
    /* +0.002f */
    value += lbl_80349044;
    resource = sprite_file_find_group(discovery_sprites_1, 1);
    *(f32 *)(resource + 0x14) = (f32)object->value_04;
    *(f32 *)(resource + 0x18) = (f32)object->value_06;
    sprite_group_emit_menu_second(resource, (void *)0, (void *)0,
                value, lbl_80349028, object->value_0C, object->value_08);

    value += lbl_80349044;
    return value;
}
