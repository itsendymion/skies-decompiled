typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct LabelNodeDrawSelectionRowObject {
    u8 pad00[0x2C];
    f32 x, y;
    u8 pad34[8];
    f32 scale;
    u8 pad40[0x34];
    f32 depth;
    u8 pad78[0x44];
    struct Selection *selection;
} LabelNodeDrawSelectionRowObject;

typedef struct Selection { u8 pad0[0x10]; s32 index; } Selection;
extern u8 *crew_portrait_groups[];
extern u8 crew_duty_labels[][9];
extern void sprite_group_emit_shared_textures(void *, void *, void *, f32, f32, f32, f32);
extern void *crew_member_record(signed char);
extern s32 crew_member_role(signed char);
extern void *crew_role_name_record(s32);
extern s32 crew_member_is_on_duty(s32);

extern const f32 lbl_8034ACA0;
extern const f32 lbl_8034ACA4;
extern const f32 lbl_8034ACA8;
extern const f32 lbl_8034ACAC;

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 amount);
extern void text_colour_stack_push(void);
extern void text_queue_at_position(s16 x, s16 y, void *text);

void label_node_draw_selection_row(LabelNodeDrawSelectionRowObject *object)
{
    f32 saved;
    s16 x = (s16)object->x;
    s16 y = (s16)object->y;
    Selection *selection = object->selection;
    f32 value = object->scale;
    u8 *resource;

    saved = text_style_get_depth();
    text_style_set_depth(lbl_8034ACA0 + object->depth);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);

    if (selection->index != -1) {
        resource = crew_portrait_groups[selection->index];
        *(f32 *)(resource + 0x14) = (f32)(x + 16);
        *(f32 *)(resource + 0x18) = (f32)(y - 2);
        sprite_group_emit_shared_textures(resource, 0, 0, lbl_8034ACA4 + object->depth,
                    lbl_8034ACA8, value, lbl_8034ACAC);
        text_queue_at_position((s16)(x + 0x60), (s16)(y + 0x1E), crew_member_record((signed char)selection->index));
        text_queue_at_position((s16)(x + 0x54), (s16)(y + 6), crew_role_name_record(crew_member_role((signed char)selection->index)));
        text_queue_at_position((s16)(x + 0xC0), (s16)(y + 6), crew_duty_labels[crew_member_is_on_duty(selection->index)]);
    }

    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
