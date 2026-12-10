typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800E96C0Member {
    s16 id_00;
    s8 level_02;
    u8 pad_03;
} Fn800E96C0Member;

typedef struct Fn800E96C0Cursor {
    u8 pad_00[0x04];
    f32 x_04;
    f32 y_08;
} Fn800E96C0Cursor;

typedef struct Fn800E96C0Resource {
    s32 flags_00;
    s32 value_04;
    u32 height_08;
    s32 value_0C;
    s16 value_10;
    s16 value_12;
    f32 x_14;
    f32 y_18;
} Fn800E96C0Resource;

typedef struct Fn800E96C0Item {
    u8 pad_00[0x12];
    s8 icon_12;
    u8 pad_13[0x11];
} Fn800E96C0Item;

typedef struct Fn800E96C0Screen {
    u8 pad_000[0x28];
    Fn800E96C0Member members_28[3];
    u8 pad_034[0x338];
    f32 top_36C;
    u8 pad_370[0x1F8];
    u8 fade_568[0x8F4];
    Fn800E96C0Cursor cursor_E5C[1];
    u8 pad_E68[0x790];
    u8 table_15F8[1];
} Fn800E96C0Screen;

extern Fn800E96C0Screen *battle_results_state;
extern const Fn800E96C0Item ship_cannon_records[];

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 value);
extern void text_colour_stack_push(void);
extern void colour_fade_record_step(void *fade);
extern void panel_record_step(void *cursor);
extern Fn800E96C0Resource *sprite_file_find_group(void *table, s32 index);
extern void sprite_group_draw_quads_state2_default(Fn800E96C0Resource *resource, s32 arg1, s32 arg2, s32 arg3, f32 value0, f32 value1, f32 value2, f32 value3);
extern s32 item_category(s16 item);
extern const char *item_data_row(s16 item);
extern void text_queue_at_position(s16 x, s16 y, const char *text);
extern void text_queue_number(s16 x, s16 y, s32 value, s32 format);

void battle_results_draw_party_panel(void)
{
    s32 handles[18] = { 0x1E, 0x2D, 0x1F, 0x1E, 0x30, 0x31, 0x36, 0x35, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x31, 0x32, 0x33, 0x34 };
    s16 x;
    s16 y;
    s32 row;
    s16 i;
    Fn800E96C0Member *member;
    Fn800E96C0Resource *resource;
    Fn800E96C0Cursor *cursor;
    f32 saved;
    f32 value;
    s16 slot;
    s8 icon;

    saved = text_style_get_depth();
    colour_fade_record_step(battle_results_state->fade_568);
    cursor = battle_results_state->cursor_E5C;
    panel_record_step(cursor);
    x = cursor->x_04;
    y = cursor->y_08;
    text_colour_stack_push();
    text_style_set_colour(0xFF160800);

    value = battle_results_state->top_36C;
    resource = sprite_file_find_group(battle_results_state->table_15F8, 8);
    resource->x_14 = (f32)(x + 0x9E);
    resource->y_18 = (f32)(y + 0x168);
    sprite_group_draw_quads_state2_default(resource, 0, 0, 1, value, 0.0f, 1.0f, 1.0f);
    value += 0.05f * (f32)resource->height_08;

    resource = sprite_file_find_group(battle_results_state->table_15F8, 10);
    resource->x_14 = (f32)(x + 0x9E);
    resource->y_18 = (f32)(y + 0x168);
    sprite_group_draw_quads_state2_default(resource, 0, 0, 1, value, 0.0f, 1.0f, 1.0f);
    value += 0.05f * (f32)resource->height_08;

    for (i = 0; i < 3; i++) {
        member = &battle_results_state->members_28[i];
        if (member->id_00 >= 0) {
            slot = item_category(member->id_00);
            if (slot == 0) {
                if (member->id_00 == 0x47 || member->id_00 == 0x49) {
                    slot = 8;
                } else if (member->id_00 == 0x48) {
                    slot = 9;
                } else if (member->id_00 < 0x10) {
                    slot = 8;
                } else if (member->id_00 < 0x20) {
                    slot = 9;
                } else if (member->id_00 < 0x30) {
                    slot = 10;
                } else if (member->id_00 < 0x3A) {
                    slot = 11;
                } else if (member->id_00 < 0x40) {
                    slot = 12;
                } else {
                    slot = 13;
                }
            } else if (slot == 5) {
                icon = ship_cannon_records[member->id_00 - 0x190].icon_12;
                switch (icon) {
                case 1:
                    slot = 15;
                    break;
                case 2:
                    slot = 16;
                    break;
                case 3:
                    slot = 17;
                    break;
                case 0:
                default:
                    slot = 14;
                    break;
                }
            }
            resource = sprite_file_find_group(battle_results_state->table_15F8, handles[slot]);
            row = y;
            row += 0x173 + i * 0x19;
            resource->x_14 = (f32)(x + 0xD8);
            resource->y_18 = (f32)row;
            sprite_group_draw_quads_state2_default(resource, 0, 0, 1, value, 0.0f, 1.0f, 1.0f);
            value += 0.05f * (f32)resource->height_08;
            text_style_set_depth(value);
            text_queue_at_position(x + 0xF0, row, item_data_row(member->id_00));
            text_queue_at_position(x + 0x1B0, row, "\x82\x77");
            text_queue_number(x + 0x1C6, row, member->level_02, 0xC002);
            value += 0.8f;
        }
    }
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
