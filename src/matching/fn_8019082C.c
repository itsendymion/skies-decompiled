typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ShipPartDrawRowObject {
    s32 field_00;
    s32 field_04;
    u8 pad_08[0x24];
    f32 field_2C;
    f32 field_30;
    u8 pad_34[8];
    f32 field_3C;
    u8 pad_40[0x34];
    f32 field_74;
    f32 field_78;
    u32 field_7C;
    u32 field_80;
    u8 pad_84[8];
    f32 field_8C;
    f32 field_90;
} ShipPartDrawRowObject;

extern void *field_menu_sprites2;
extern void *field_menu_sprites3;
typedef struct Equipment { char name[18]; s8 kind; u8 pad[17]; } Equipment;
extern Equipment ship_cannon_records[];
extern char menu_empty_name[];
extern const f32 lbl_8034B444;

typedef struct Sprite { u8 pad[0x14]; f32 x; f32 y; } Sprite;
extern Sprite *sprite_file_find_group(void *owner, s32 id);
extern void sprite_group_draw_quads_state2_default(void *arg0, f32 value0, f32 value1, void *arg1, void *arg2, f32 value2, f32 value3, s32 mode);
extern void sprite_group_emit_menu_fourth(void *arg0, f32 value0, f32 value1, void *arg1, void *arg2, f32 value2, f32 value3);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 value);
extern void text_colour_stack_push(void);
extern void text_queue_at_position(s16 x, s16 y, void *text);

void ship_part_draw_row(ShipPartDrawRowObject *self, s32 index)
{
    f32 saved;
    s16 x = (s16)self->field_2C;
    s16 y = (s16)self->field_30;
    s8 state;
    Sprite *resource;
    void *text;
    s32 name_index;
    f32 scale;

    switch (self->field_04) {
    case 0x70:
        x += 12;
        break;
    case 0x71:
        x += 12;
        break;
    case 0x74:
    default:
        break;
    }

    if (index != -1) {
        state = ship_cannon_records[index - 400].kind;
        switch (state) {
        case 0:
            resource = sprite_file_find_group(field_menu_sprites2, 0x3D);
            break;
        case 1:
            resource = sprite_file_find_group(field_menu_sprites2, 0x3E);
            break;
        case 2:
            resource = sprite_file_find_group(field_menu_sprites2, 0x3F);
            break;
        case 3:
            if (index == 0x1AF) {
                resource = sprite_file_find_group(field_menu_sprites2, 0x64);
            } else {
                resource = sprite_file_find_group(field_menu_sprites2, 0x40);
            }
            break;
        case -1:
        default:
            resource = 0;
            text = menu_empty_name;
            break;
        }
    } else {
        resource = 0;
        text = menu_empty_name;
    }

    if (resource != 0) {
        resource->x = (f32)(x + 0x10);
        resource->y = (f32)(y + 6);
        scale = self->field_3C;
        sprite_group_draw_quads_state2_default(resource, lbl_8034B444 + self->field_74, self->field_78, (void *)self->field_80, (void *)self->field_7C, scale, self->field_8C + self->field_90, 1);

        name_index = index - 0x190;
        if (name_index < 0 || name_index >= 0x28) {
            return;
        }
        text = ship_cannon_records[index - 0x190].name;
    }

    saved = text_style_get_depth();
    text_style_set_depth(lbl_8034B444 + self->field_74);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);
    text_queue_at_position((s16)(x + 0x32), (s16)(y + 6), text);
    text_colour_stack_pop(1);
    text_style_set_depth(saved);

    resource = sprite_file_find_group(field_menu_sprites3, 0x10);
    resource->x = (f32)(x + 4);
    resource->y = (f32)(y + 0x1E);
    scale = self->field_3C;
    sprite_group_emit_menu_fourth(resource, lbl_8034B444 + self->field_74, self->field_78, (void *)self->field_80, (void *)self->field_7C, scale, self->field_8C + self->field_90);

    resource = sprite_file_find_group(field_menu_sprites3, 0x14);
    resource->x = (f32)(x + 0x4C);
    resource->y = (f32)(y + 0x1E);
    scale = self->field_3C;
    sprite_group_emit_menu_fourth(resource, lbl_8034B444 + self->field_74, self->field_78, (void *)self->field_80, (void *)self->field_7C, scale, self->field_8C + self->field_90);

    resource = sprite_file_find_group(field_menu_sprites3, 0x19);
    resource->x = (f32)(x + 0x94);
    resource->y = (f32)(y + 0x1E);
    scale = self->field_3C;
    sprite_group_emit_menu_fourth(resource, lbl_8034B444 + self->field_74, self->field_78, (void *)self->field_80, (void *)self->field_7C, scale, self->field_8C + self->field_90);

    resource = sprite_file_find_group(field_menu_sprites3, 0x3C);
    resource->x = (f32)(x + 0xDC);
    resource->y = (f32)(y + 0x1E);
    scale = self->field_3C;
    sprite_group_emit_menu_fourth(resource, lbl_8034B444 + self->field_74, self->field_78, (void *)self->field_80, (void *)self->field_7C, scale, self->field_8C + self->field_90);
}
