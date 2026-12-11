typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleResultsDrawStatRowSprite {
    s32 flags_00;
    s32 value_04;
    u32 height_08;
    s32 value_0C;
    s32 value_10;
    f32 x_14;
    f32 y_18;
} BattleResultsDrawStatRowSprite;

typedef struct BattleResultsDrawStatRowFade {
    u8 pad_00[0x18];
} BattleResultsDrawStatRowFade;

typedef struct BattleResultsDrawStatRowAnchor {
    u8 pad_00[0x04];
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x60];
} BattleResultsDrawStatRowAnchor;

typedef struct BattleResultsDrawStatRowState {
    u8 pad_000[0x370];
    BattleResultsDrawStatRowFade fades_370[4];
    u8 pad_3D0[0x580 - 0x3D0];
    BattleResultsDrawStatRowAnchor anchors_580[4];
    u8 pad_730[0x15F8 - 0x730];
    u8 table_15F8[1];
} BattleResultsDrawStatRowState;

typedef struct BattleResultsDrawStatRowCell {
    s16 x;
    s16 y;
} BattleResultsDrawStatRowCell;

extern BattleResultsDrawStatRowState *battle_results_state;

extern f32 text_style_get_depth(void);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 colour);
extern void text_style_set_depth(f32 depth);
extern void text_colour_stack_pop(s32 amount);
extern void colour_fade_record_step(void *fade);
extern void panel_record_step(void *record);
extern void *sprite_file_find_group(void *table, s32 index);
extern void sprite_group_draw_quads_state2_default(void *sprite, void *arg1, void *arg2, void *arg3, f32 depth, f32 value1, f32 value2, f32 value3);
extern void text_queue_at_position(s32 x, s32 y, const char *text);
extern void text_queue_number(s32 x, s32 y, s32 value, s32 format);

void battle_results_draw_stat_row(f32 depth, s16 kind, s16 row, s32 value0, s32 value1, s32 value2, s32 value3, s32 slot)
{
    s32 values[4];
    BattleResultsDrawStatRowCell cells[4] = { { 0x1A0, 0x5E }, { 0x224, 0x5E }, { 0x1A0, 0x76 }, { 0x224, 0x76 } };
    s16 row_offset;
    BattleResultsDrawStatRowCell *cell;
    s32 x;
    s32 *value;
    s32 y;
    s32 origin_y;
    s16 base_x;
    s16 base_y;
    BattleResultsDrawStatRowSprite *sprite;
    BattleResultsDrawStatRowAnchor *anchor;
    s32 *entry;
    BattleResultsDrawStatRowCell *pos;
    s32 row_y;
    s16 i;
    f32 saved_depth;
    f32 text_depth;

    values[0] = value0;
    values[1] = value1;
    values[2] = value2;
    values[3] = value3;

    saved_depth = text_style_get_depth();
    text_colour_stack_push();
    text_style_set_colour(0xFF160800);
    colour_fade_record_step(&battle_results_state->fades_370[slot]);
    anchor = &battle_results_state->anchors_580[slot];
    panel_record_step(anchor);
    base_x = (s16)anchor->x_04;
    base_y = (s16)anchor->y_08;

    sprite = (BattleResultsDrawStatRowSprite *)sprite_file_find_group(battle_results_state->table_15F8, 9);
    row_offset = row * 64;
    x = base_x + 0x148;
    sprite->x_14 = (f32)x;
    origin_y = base_y;
    y = row_offset + 0x58 + origin_y;
    sprite->y_18 = (f32)y;
    sprite_group_draw_quads_state2_default(sprite, 0, 0, (void *)1, depth, 0.0f, 1.0f, 1.0f);
    depth += 0.05f * (f32)sprite->height_08;

    switch (kind) {
    case 2:
        sprite = (BattleResultsDrawStatRowSprite *)sprite_file_find_group(battle_results_state->table_15F8, 0xD);
        break;
    case 3:
        sprite = (BattleResultsDrawStatRowSprite *)sprite_file_find_group(battle_results_state->table_15F8, 0xE);
        break;
    case 4:
        sprite = (BattleResultsDrawStatRowSprite *)sprite_file_find_group(battle_results_state->table_15F8, 0xC);
        break;
    default:
        sprite = (BattleResultsDrawStatRowSprite *)sprite_file_find_group(battle_results_state->table_15F8, 0xC);
        break;
    }
    sprite->x_14 = (f32)x;
    sprite->y_18 = (f32)y;
    sprite_group_draw_quads_state2_default(sprite, 0, 0, (void *)1, depth, 0.0f, 1.0f, 1.0f);
    depth += 0.05f * (f32)sprite->height_08;

    text_depth = depth;
    text_style_set_depth(text_depth);
    row_y = row_offset + origin_y;
    value = values;
    cell = cells;
    entry = value;
    pos = cell;
    for (i = 0; i < 4; entry++, pos++, i++) {
        if (*entry >= 0) {
            pos->x += base_x;
            pos->y += row_y;
            if (*entry < 1000) {
                text_queue_at_position(pos->x, pos->y, "+");
            }
            text_queue_number((s16)(pos->x + 2), pos->y, *entry, 0xC004);
        }
    }
    text_depth += 10.0f;
    text_style_set_depth(text_depth);
    text_style_set_colour(0xFF16FF00);
    for (i = 0; i < 4; value++, cell++, i++) {
        if (*value > 0) {
            cell->x -= 1;
            cell->y -= 1;
            if (*value < 1000) {
                text_queue_at_position(cell->x, cell->y, "+");
            }
            text_queue_number((s16)(cell->x + 2), cell->y, *value, 0xC004);
        }
    }
    text_style_set_depth(saved_depth);
    text_colour_stack_pop(1);
}
