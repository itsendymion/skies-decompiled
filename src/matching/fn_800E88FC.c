typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleResultsDrawItemRowFade {
    u8 pad_00[0x18];
} BattleResultsDrawItemRowFade;

typedef struct BattleResultsDrawItemRowCursor {
    u8 pad_00[0x04];
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x60];
} BattleResultsDrawItemRowCursor;

typedef struct BattleResultsDrawItemRowResource {
    s32 flags_00;
    s32 value_04;
    u32 width_08;
    s32 value_0C;
    s16 value_10;
    s16 value_12;
    f32 x_14;
    f32 y_18;
} BattleResultsDrawItemRowResource;

typedef struct BattleResultsDrawItemRowScreen {
    u8 pad_000[0x370];
    BattleResultsDrawItemRowFade fades_370[4];
    u8 pad_3D0[0x580 - 0x3D0];
    BattleResultsDrawItemRowCursor cursors_580[4];
    u8 pad_730[0x15F8 - 0x730];
    u8 table_15F8[1];
} BattleResultsDrawItemRowScreen;

typedef struct BattleResultsDrawItemRowItem {
    char name_00[0x11];
    s8 icon_11;
    u8 pad_12[0x1E];
} BattleResultsDrawItemRowItem;

extern BattleResultsDrawItemRowScreen *battle_results_state;
extern const u32 battle_results_item_icons[6];
extern const char battle_results_magic_suffix[];
extern const BattleResultsDrawItemRowItem magic_records[];
extern const f32 lbl_803497B0;

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 value);
extern void text_colour_stack_push(void);
extern void colour_fade_record_step(BattleResultsDrawItemRowFade *fade);
extern void panel_record_step(BattleResultsDrawItemRowCursor *cursor);
extern BattleResultsDrawItemRowResource *sprite_file_find_group(void *table, s32 index);
extern void sprite_group_draw_quads_state2_default(BattleResultsDrawItemRowResource *resource, s32 arg1, s32 arg2, s32 arg3, f32 value0, f32 value1, f32 value2, f32 value3);
extern char *fn_8025F120(char *dst, const char *src);
extern char *fn_8025F0B0(char *dst, const char *src);
extern void text_queue_at_position(s16 x, s16 y, const char *text);

/* Same sprite-draw helper as battle_results_draw_level_rows: place resource `id` at (x, y), draw it at
 * depth `value` and return the depth advanced by 0.05 per unit of its width. */
static inline f32 fn_800E88FC_draw(s32 id, s32 x, s32 y, f32 value)
{
    BattleResultsDrawItemRowResource *resource;

    resource = sprite_file_find_group(battle_results_state->table_15F8, id);
    resource->x_14 = (f32)x;
    resource->y_18 = (f32)y;
    sprite_group_draw_quads_state2_default(resource, 0, 0, 1, value, 0.0f, 1.0f, 1.0f);
    return value + 0.05f * (f32)resource->width_08;
}

void battle_results_draw_item_row(s16 row, s32 first_item, s32 second_item, s32 slot, f32 depth)
{
    char text[0x18];
    u32 icons[6];
    BattleResultsDrawItemRowCursor *cursor;
    f32 saved;
    s16 x;
    s16 y;
    s16 i;
    s32 item;

    icons[0] = battle_results_item_icons[0];
    icons[1] = battle_results_item_icons[1];
    icons[2] = battle_results_item_icons[2];
    icons[3] = battle_results_item_icons[3];
    icons[4] = battle_results_item_icons[4];
    icons[5] = battle_results_item_icons[5];
    saved = text_style_get_depth();
    text_colour_stack_push();
    text_style_set_colour(0xFF160800);

    colour_fade_record_step(&battle_results_state->fades_370[slot]);
    cursor = &battle_results_state->cursors_580[slot];
    panel_record_step(cursor);

    x = cursor->x_04;
    y = cursor->y_08;
    depth = fn_800E88FC_draw(9, x + 0x148, y + (row * 64 + 0x58), depth);
    depth = fn_800E88FC_draw(0x16, x + 0x148, y + (row * 64 + 0x58), depth);

    for (i = 0; i < 2; i++) {
        item = first_item;
        if (i != 0) {
            item = second_item;
        }
        if (item < 0) {
            continue;
        }
        depth = fn_800E88FC_draw(icons[magic_records[item].icon_11], x + 0x158, y + (row * 64 + i * 0x18 + 0x5E), depth);
        text_style_set_depth(depth);
        fn_8025F120(text, magic_records[item].name_00);
        fn_8025F0B0(text, battle_results_magic_suffix);
        text_queue_at_position(x + 0x170, y + (row * 64 + i * 0x18 + 0x5E), text);
        depth += lbl_803497B0;
    }

    text_style_set_depth(saved);
    text_colour_stack_pop(1);
}
