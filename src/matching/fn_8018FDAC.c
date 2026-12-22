typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipAccessoryDrawRowResource {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} ShipAccessoryDrawRowResource;

typedef struct ShipAccessoryDrawRowPayload {
    u8 pad_00[0x2C];
    f32 x_2C;
    f32 y_30;
    u8 pad_34[8];
    f32 depth_3C;
    u8 pad_40[0x34];
    f32 scale_74;
    f32 z_78;
    u32 data_7C;
    u32 data_80;
    u8 pad_84[8];
    f32 width_8C;
    f32 height_90;
} ShipAccessoryDrawRowPayload;

extern void *field_menu_sprites2;
extern void *field_menu_sprites3;
extern const double lbl_8034B438;
extern const f32 lbl_8034B444;
extern const char ship_accessory_records[];
extern const char menu_empty_name[];

extern ShipAccessoryDrawRowResource *sprite_file_find_group(void *owner, s32 id);
extern void sprite_group_draw_quads_state2_default(f32 depth, f32 left, void *resource, u32 flags_a, u32 flags_b, f32 scale, f32 amount, s32 mode);
extern void sprite_group_emit_menu_fourth(void *resource, f32 depth, f32 left, u32 flags_a, u32 flags_b, f32 scale, f32 amount);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 value);
extern void text_queue_at_position(s16 x, s16 y, const char *text);

void ship_accessory_draw_row(ShipAccessoryDrawRowPayload *self, s32 arg1)
{
    s16 x = (s16)self->x_2C;
    s16 y = (s16)self->y_30;
    const char *text;
    f32 saved;
    s32 index;
    f32 scale;

    if (arg1 != -1) {
        ShipAccessoryDrawRowResource *resource = sprite_file_find_group(field_menu_sprites2, 0x42);

        resource->x_14 = (f32)(x + 0x10);
        resource->y_18 = (f32)(y + 6);
        sprite_group_draw_quads_state2_default(lbl_8034B444 + self->scale_74, self->z_78, resource, self->data_80, self->data_7C, self->depth_3C, self->width_8C + self->height_90, 1);

        text = ship_accessory_records + (arg1 - 0x1B8) * 0x28;
    } else {
        text = menu_empty_name;
    }

    index = arg1 - 0x1B8;
    if (index < 0 || index >= 0x28) {
        return;
    }

    saved = text_style_get_depth();

    text_style_set_depth(lbl_8034B444 + self->scale_74);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);
    text_queue_at_position((s16)(x + 0x32), (s16)(y + 6), text);
    text_colour_stack_pop(1);
    text_style_set_depth(saved);

    {
        ShipAccessoryDrawRowResource *resource = sprite_file_find_group(field_menu_sprites3, 0x11);
        resource->x_14 = (f32)(x + 4);
        resource->y_18 = (f32)(y + 0x1E);
        scale = self->depth_3C;
        sprite_group_emit_menu_fourth(resource, lbl_8034B444 + self->scale_74, self->z_78, self->data_80, self->data_7C, scale, self->width_8C + self->height_90);
    }
    {
        ShipAccessoryDrawRowResource *resource = sprite_file_find_group(field_menu_sprites3, 0x13);
        resource->x_14 = (f32)(x + 0x4C);
        resource->y_18 = (f32)(y + 0x1E);
        scale = self->depth_3C;
        sprite_group_emit_menu_fourth(resource, lbl_8034B444 + self->scale_74, self->z_78, self->data_80, self->data_7C, scale, self->width_8C + self->height_90);
    }
    {
        ShipAccessoryDrawRowResource *resource = sprite_file_find_group(field_menu_sprites3, 0x15);
        resource->x_14 = (f32)(x + 0x94);
        resource->y_18 = (f32)(y + 0x1E);
        scale = self->depth_3C;
        sprite_group_emit_menu_fourth(resource, lbl_8034B444 + self->scale_74, self->z_78, self->data_80, self->data_7C, scale, self->width_8C + self->height_90);
    }
    {
        ShipAccessoryDrawRowResource *resource = sprite_file_find_group(field_menu_sprites3, 0x16);
        resource->x_14 = (f32)(x + 0xDC);
        resource->y_18 = (f32)(y + 0x1E);
        sprite_group_emit_menu_fourth(resource, lbl_8034B444 + self->scale_74, self->z_78, self->data_80, self->data_7C, self->depth_3C, self->width_8C + self->height_90);
    }
}
