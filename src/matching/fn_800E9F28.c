typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleResultsDrawNumberPanelCursor {
    u8 pad_00[0x04];
    f32 x_04;
    f32 y_08;
} BattleResultsDrawNumberPanelCursor;

typedef struct BattleResultsDrawNumberPanelResource {
    s32 flags_00;
    s32 value_04;
    u32 width_08;
    s32 value_0C;
    s16 value_10;
    s16 value_12;
    f32 x_14;
    f32 y_18;
} BattleResultsDrawNumberPanelResource;

typedef struct BattleResultsDrawNumberPanelScreen {
    u8 pad_000[0x04];
    u32 mode_004;
    u32 flag_008;
    u8 pad_00C[0x04];
    s32 count_010;
    s32 count_014;
    u8 pad_018[0x350];
    f32 top_368;
    u8 pad_36C[0x1E4];
    u8 fade_550[0x08];
    s32 highlight_558;
    u8 pad_55C[0x894];
    BattleResultsDrawNumberPanelCursor cursor_DF0;
    u8 pad_DFC[0x7FC];
    u8 table_15F8[1];
} BattleResultsDrawNumberPanelScreen;

extern BattleResultsDrawNumberPanelScreen *battle_results_state;
extern const f32 lbl_803497B0;

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 value);
extern void text_colour_stack_push(void);
extern void colour_fade_record_step(void *fade);
extern void panel_record_step(void *cursor);
extern BattleResultsDrawNumberPanelResource *sprite_file_find_group(void *table, s32 index);
extern void sprite_group_draw_quads_state2_default(BattleResultsDrawNumberPanelResource *resource, s32 arg1, s32 arg2, s32 arg3, f32 value0, f32 value1, f32 value2, f32 value3);
extern void text_queue_number(s16 x, s16 y, s32 value, s32 format);

void battle_results_draw_number_panel(s32 first, u32 second, s32 third)
{
    BattleResultsDrawNumberPanelCursor *cursor;
    s16 x;
    s16 y;
    BattleResultsDrawNumberPanelResource *resource;
    f32 value;
    f32 saved;
    f32 top;

    colour_fade_record_step(battle_results_state->fade_550);
    cursor = &battle_results_state->cursor_DF0;
    panel_record_step(cursor);
    x = cursor->x_04;
    y = cursor->y_08;

    top = battle_results_state->top_368;
    resource = sprite_file_find_group(battle_results_state->table_15F8, 6);
    resource->x_14 = (f32)(x + 0x47);
    /* retail widens y once (extsh r31) and reuses it for both draws and the text rows */
    resource->y_18 = (f32)(s32)y;
    sprite_group_draw_quads_state2_default(resource, 0, 0, 1, top, 0.0f, 1.0f, 1.0f);
    value = top + 0.05f * (f32)resource->width_08;

    resource = sprite_file_find_group(battle_results_state->table_15F8, 7);
    resource->x_14 = (f32)(x + 0x47);
    resource->y_18 = (f32)(s32)y;
    sprite_group_draw_quads_state2_default(resource, 0, 0, 1, value, 0.0f, 1.0f, 1.0f);
    value += 0.05f * (f32)resource->width_08;

    saved = text_style_get_depth();
    text_colour_stack_push();
    text_style_set_depth(value);
    text_style_set_colour(0xFF160800);
    text_queue_number(x + 0x97, y + 0x24, first, 0xC008);
    text_queue_number(x + 0x176, y + 0x24, second, 0xC004);
    text_queue_number(x + 0x1AF, y + 0x24, third, 0xC008);
    text_style_set_depth(value + lbl_803497B0);

    if (battle_results_state->count_010 > 0 && battle_results_state->mode_004 > 2) {
        text_style_set_colour(battle_results_state->highlight_558);
        text_queue_number(x + 0x96, y + 0x23, first, 0xC008);
    }
    if (battle_results_state->mode_004 == 9 && battle_results_state->count_014 > 0 && battle_results_state->flag_008 != 0) {
        text_style_set_colour(battle_results_state->highlight_558);
        text_queue_number(x + 0x175, y + 0x23, second, 0xC004);
    }
    if (battle_results_state->mode_004 == 2) {
        text_style_set_colour(battle_results_state->highlight_558);
        text_queue_number(x + 0x1AE, y + 0x23, third, 0xC008);
    }
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
