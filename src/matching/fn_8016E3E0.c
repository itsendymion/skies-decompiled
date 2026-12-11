typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct LabelNodeDrawCupilEntryObject {
    s32 field_00;
    s32 field_04;
    s32 field_08;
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
    u32 field_44;
    u8 field_48;
    u8 field_49;
    u16 field_4A;
    u16 field_4C;
    u16 field_4E;
    u32 fields_50[9];
    f32 field_74;
} LabelNodeDrawCupilEntryObject;

extern const f32 lbl_8034ACA0;
extern const f32 lbl_8034ACA4;
extern const f32 lbl_8034ACA8;
extern const f32 lbl_8034ACAC;
extern void *field_menu_sprites2;

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 amount);
extern void text_colour_stack_push(void);
extern void *sprite_file_find_group(void *table, s32 index);
extern void sprite_group_draw_quads_state2_default(void *arg0, void *arg1, void *arg2, void *arg3,
                        f32 value0, f32 value1, f32 value2, f32 value3);
extern void *field_menu_cupil_name(void);
extern void text_queue_at_position(s16 x, s16 y, void *text);

void label_node_draw_cupil_entry(LabelNodeDrawCupilEntryObject *object)
{
    f32 saved;
    s16 x = (s16)object->field_2C;
    s16 y = (s16)object->field_30;
    f32 value = object->field_3C;
    u8 *resource;

    saved = text_style_get_depth();
    text_style_set_depth(lbl_8034ACA0 + object->field_74);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);

    resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x1D);
    *(f32 *)(resource + 0x14) = (f32)(x + 16);
    *(f32 *)(resource + 0x18) = (f32)(y - 2);
    sprite_group_draw_quads_state2_default(resource, 0, 0, (void *)1,
                lbl_8034ACA4 + object->field_74,
                lbl_8034ACA8, value, lbl_8034ACAC);
    text_queue_at_position((s16)(x + 0x54), (s16)(y + 6), field_menu_cupil_name());

    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
