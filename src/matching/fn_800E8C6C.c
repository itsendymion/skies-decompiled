typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleResultsDrawBonusRowEntry {
    s16 side_00;
    s8 shown_02[2];
    s16 kind_04[2];
    s16 index_08[2];
    f32 value_0C[2];
} BattleResultsDrawBonusRowEntry;

typedef struct BattleResultsDrawBonusRowFade {
    u8 pad_00[0x08];
    s32 colour_08;
    u8 pad_0C[0x0C];
} BattleResultsDrawBonusRowFade;

typedef struct BattleResultsDrawBonusRowCursor {
    u8 pad_00[0x04];
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x60];
} BattleResultsDrawBonusRowCursor;

typedef struct BattleResultsDrawBonusRowResource {
    s32 flags_00;
    s32 value_04;
    u32 width_08;
    s32 value_0C;
    s16 value_10;
    s16 value_12;
    f32 x_14;
    f32 y_18;
} BattleResultsDrawBonusRowResource;

typedef struct BattleResultsDrawBonusRowScreen {
    u8 pad_000[0x04];
    u32 mode_004;
    u8 pad_008[0x2C8 - 0x08];
    BattleResultsDrawBonusRowEntry entries_2C8[4];
    u8 pad_318[0x370 - 0x318];
    BattleResultsDrawBonusRowFade fades_370[4];
    u8 pad_3D0[0x580 - 0x3D0];
    BattleResultsDrawBonusRowCursor cursors_580[4];
    u8 pad_730[0x15F8 - 0x730];
    u8 table_15F8[1];
} BattleResultsDrawBonusRowScreen;

typedef struct BattleResultsDrawBonusRowPoint {
    s32 x;
    s32 y;
} BattleResultsDrawBonusRowPoint;

typedef struct BattleResultsDrawBonusRowValues {
    s32 values_00[6];
    s16 flags_18[6];
} BattleResultsDrawBonusRowValues;

extern BattleResultsDrawBonusRowScreen *battle_results_state;

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 value);
extern void text_colour_stack_push(void);
extern void colour_fade_record_step(BattleResultsDrawBonusRowFade *fade);
extern void panel_record_step(BattleResultsDrawBonusRowCursor *cursor);
extern BattleResultsDrawBonusRowResource *sprite_file_find_group(void *table, s32 index);
extern void sprite_group_draw_quads_state2_default(BattleResultsDrawBonusRowResource *resource, s32 arg1, s32 arg2, s32 arg3, f32 value0, f32 value1, f32 value2, f32 value3);
extern void text_queue_at_position(s16 x, s16 y, const char *text);
extern void text_queue_number(s16 x, s16 y, s32 value, s32 format);

/* Same sprite-draw helper as battle_results_draw_item_row/fn_800E9B04: place resource `id` at (x, y), draw it at
 * depth `value` and return the depth advanced by 0.05 per unit of its width. */
static inline f32 fn_800E8C6C_draw(s32 id, s32 x, s32 y, f32 value)
{
    BattleResultsDrawBonusRowResource *resource;

    resource = sprite_file_find_group(battle_results_state->table_15F8, id);
    resource->x_14 = (f32)x;
    resource->y_18 = (f32)y;
    sprite_group_draw_quads_state2_default(resource, 0, 0, 1, value, 0.0f, 1.0f, 1.0f);
    return value + 0.05f * (f32)resource->width_08;
}

void battle_results_draw_bonus_row(s16 row, BattleResultsDrawBonusRowValues *values, s16 slot, f32 depth)
{
    s16 row_offset;
    s16 x;
    s16 y;
    s16 i;
    s16 text_x;
    s16 text_y;
    s32 *value;
    s16 *flag;
    BattleResultsDrawBonusRowCursor *cursor;
    f32 saved;
    f32 current;
    f32 highlight;
    BattleResultsDrawBonusRowPoint points[6] = { { 0x17D, 0x5E }, { 0x1DD, 0x5E }, { 0x23D, 0x5E },
                                  { 0x17D, 0x76 }, { 0x1DD, 0x76 }, { 0x23D, 0x76 } };

    saved = text_style_get_depth();
    text_colour_stack_push();
    text_style_set_colour(0xFF160800);
    colour_fade_record_step(&battle_results_state->fades_370[slot]);
    cursor = &battle_results_state->cursors_580[slot];
    panel_record_step(cursor);
    x = cursor->x_04;
    y = cursor->y_08;
    row_offset = row * 64;
    current = fn_800E8C6C_draw(9, x + 0x148, row_offset + 0x58 + y, depth);
    current = fn_800E8C6C_draw(0x17, x + 0x148, row_offset + 0x58 + y, current);
    highlight = current + 1.25f;
    text_style_set_depth(current);

    value = values->values_00;
    flag = values->flags_18;
    for (i = 0; i < 6; i++, value++, flag++) {
        text_x = x + points[i].x;
        text_y = y + (row_offset + points[i].y);
        text_style_set_colour(0xFF160800);
        if (*value > 0) {
            if (*flag >= 0) {
                text_style_set_depth(current);
                text_queue_number(text_x, text_y, *value, 0xC004);
                current += 0.1f;
                if (*flag > 0) {
                    if (battle_results_state->mode_004 == 9) {
                        /* Colour of the fade selected by this row's current side. */
                        text_style_set_colour(battle_results_state->fades_370[battle_results_state->entries_2C8[row]
                                        .index_08[battle_results_state->entries_2C8[row].side_00]].colour_08);
                    } else {
                        text_style_set_colour(0xFF16FF00);
                    }
                    text_style_set_depth(highlight);
                    text_queue_number(text_x - 1, text_y - 1, *value, 0xC004);
                    highlight += 0.1f;
                }
            }
        } else {
            text_style_set_depth(current);
            text_queue_at_position(text_x, text_y, "----");
            current += 0.1f;
        }
    }
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
