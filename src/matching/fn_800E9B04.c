typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleResultsDrawLevelRowsRow {
    u8 name_00;
    u8 level_01;
    u8 pad_02[0x0A];
} BattleResultsDrawLevelRowsRow;

typedef struct BattleResultsDrawLevelRowsFade {
    u8 pad_00[0x08];
    s32 colour_08;
    u8 pad_0C[0x0C];
} BattleResultsDrawLevelRowsFade;

typedef struct BattleResultsDrawLevelRowsCursor {
    u8 pad_00[0x04];
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x60];
} BattleResultsDrawLevelRowsCursor;

typedef struct BattleResultsDrawLevelRowsResource {
    s32 flags_00;
    s32 value_04;
    u32 width_08;
    s32 value_0C;
    s16 value_10;
    s16 value_12;
    f32 x_14;
    f32 y_18;
} BattleResultsDrawLevelRowsResource;

typedef struct BattleResultsDrawLevelRowsScreen {
    u8 pad_000[0x0C];
    s32 count_00C;
    u8 pad_010[0x40];
    BattleResultsDrawLevelRowsRow rows_050[4];
    u8 pad_080[0x318 - 0x80];
    f32 top_318[4];
    u8 pad_328[0x370 - 0x328];
    BattleResultsDrawLevelRowsFade fades_370[4];
    u8 pad_3D0[0x580 - 0x3D0];
    BattleResultsDrawLevelRowsCursor cursors_580[4];
    u8 pad_730[0x15F8 - 0x730];
    u8 table_15F8[1];
} BattleResultsDrawLevelRowsScreen;

typedef struct BattleResultsDrawLevelRowsMember {
    u8 pad_00[0x5C];
} BattleResultsDrawLevelRowsMember;

extern BattleResultsDrawLevelRowsScreen *battle_results_state;
extern BattleResultsDrawLevelRowsMember game_progress[];
extern const f32 lbl_803497B0;

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 value);
extern void text_colour_stack_push(void);
extern void colour_fade_record_step(void *fade);
extern void panel_record_step(void *cursor);
extern BattleResultsDrawLevelRowsResource *sprite_file_find_group(void *table, s32 index);
extern void sprite_group_draw_quads_state2_default(BattleResultsDrawLevelRowsResource *resource, s32 arg1, s32 arg2, s32 arg3, f32 value0, f32 value1, f32 value2, f32 value3);
extern void text_queue_at_position(s16 x, s16 y, const char *text);
extern void text_queue_number(s16 x, s16 y, s32 value, s32 format);

static inline f32 fn_800E9B04_draw(s32 id, s32 x, s32 y, f32 value)
{
    BattleResultsDrawLevelRowsResource *resource;

    resource = sprite_file_find_group(battle_results_state->table_15F8, id);
    resource->x_14 = (f32)x;
    resource->y_18 = (f32)y;
    sprite_group_draw_quads_state2_default(resource, 0, 0, 1, value, 0.0f, 1.0f, 1.0f);
    return value + 0.05f * (f32)resource->width_08;
}

void battle_results_draw_level_rows(void)
{
    s16 i;
    BattleResultsDrawLevelRowsCursor *cursor;
    BattleResultsDrawLevelRowsFade *fade;
    s16 x;
    s16 y;
    char member;
    f32 saved;
    f32 value;

    saved = text_style_get_depth();
    for (i = 0; i < battle_results_state->count_00C; i++) {
        member = battle_results_state->rows_050[i].name_00;
        text_colour_stack_push();
        text_style_set_colour(0xFF160800);
        fade = &battle_results_state->fades_370[i];
        colour_fade_record_step(fade);
        cursor = &battle_results_state->cursors_580[i];
        panel_record_step(cursor);
        x = cursor->x_04;
        y = cursor->y_08;
        value = battle_results_state->top_318[i];

        value = fn_800E9B04_draw(15, x - 8, y + (i * 64 + 0x58), value);
        value = fn_800E9B04_draw(16, x - 8, y + (i * 64 + 0x58), value);
        value = fn_800E9B04_draw(17, x - 8, y + (i * 64 + 0x58), value);
        value = fn_800E9B04_draw(member + 24, x + 16, y + (i * 64 + 0x56), value);

        text_style_set_depth(value);
        text_queue_at_position(x + 0x4E, y + (i * 64 + 0x5E), (const char *)&game_progress[member]);
        text_queue_at_position(x + 0xD8, y + (i * 64 + 0x5E), "Lv");
        text_queue_number(x + 0xF0, y + (i * 64 + 0x5E), battle_results_state->rows_050[i].level_01, 0xC002);
        text_style_set_depth(value + lbl_803497B0);
        text_style_set_colour(fade->colour_08);
        text_queue_number(x + 0xEF, y + (i * 64 + 0x5D), battle_results_state->rows_050[i].level_01, 0xC002);
        text_colour_stack_pop(1);
    }
    text_style_set_depth(saved);
}
