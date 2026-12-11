typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct LevelUpQueueDrawRecord {
    s16 flags_00;
    u8 pad_02[2];
    u32 value_04;
    void *asset_08;
    u32 value_0C;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    s16 field_16;
} LevelUpQueueDrawRecord;

typedef struct LevelUpQueueDrawObject {
    u8 pad_00[4];
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x60];
} LevelUpQueueDrawObject;

typedef struct LevelUpQueueDrawQueue {
    s16 busy_00[2];
    u8 pad_04[4];
    s8 shift_08;
    s8 slots_09[99];
    s8 current_6C[2];
} LevelUpQueueDrawQueue;

typedef struct LevelUpQueueDrawEntry {
    s16 side_00;
    s8 shown_02[2];
    s16 kind_04[2];
    s16 index_08[2];
    f32 value_0C[2];
} LevelUpQueueDrawEntry;

typedef struct LevelUpQueueDrawState {
    u8 pad_000[0x370];
    LevelUpQueueDrawRecord records_370[21];
    u8 pad_568[0x18];
    LevelUpQueueDrawObject objects_580[0x16];
    LevelUpQueueDrawQueue queues_EC8[4];
    LevelUpQueueDrawEntry entries_1080[4];
    LevelUpQueueDrawRecord records_10D0[8];
    LevelUpQueueDrawObject objects_1190[10];
    u8 pad_15C8[0x30];
    u8 table_15F8[1];
} LevelUpQueueDrawState;

typedef struct LevelUpQueueDrawChild {
    u8 pad_00[0x14];
    void *asset_14;
} LevelUpQueueDrawChild;

typedef struct LevelUpQueueDrawResource {
    s32 flags_00;
    LevelUpQueueDrawChild *child_04;
    u32 width_08;
    s32 value_0C;
    s16 value_10;
    s16 value_12;
    f32 x_14;
    f32 y_18;
} LevelUpQueueDrawResource;

extern LevelUpQueueDrawState *battle_results_state;

extern void colour_fade_record_step(void *fade);
extern void panel_record_step(void *cursor);
extern LevelUpQueueDrawResource *sprite_file_find_group(void *table, s32 index);
extern void sprite_group_draw_quads_state2_default(LevelUpQueueDrawResource *resource, s32 arg1, s32 arg2, s32 arg3, f32 value0, f32 value1, f32 value2, f32 value3);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 value);
extern void text_colour_stack_push(void);
extern void text_queue_at_position(s16 x, s16 y, const char *text);
extern void text_queue_number(s16 x, s16 y, s32 value, s32 format);

static inline f32 draw_part(s32 id, f32 x, f32 y, f32 depth)
{
    LevelUpQueueDrawResource *resource;

    resource = sprite_file_find_group(battle_results_state->table_15F8, id);
    resource->x_14 = x;
    resource->y_18 = y;
    sprite_group_draw_quads_state2_default(resource, 0, 0, 1, depth, 0.0f, 1.0f, 1.0f);
    return depth + 0.05f * (f32)resource->width_08;
}

static inline f32 draw_swapped(s32 id, f32 x, f32 y, f32 depth, void *asset, s32 mode)
{
    LevelUpQueueDrawResource *resource;
    void *saved;

    resource = sprite_file_find_group(battle_results_state->table_15F8, id);
    saved = resource->child_04->asset_14;
    resource->x_14 = x;
    resource->y_18 = y;
    resource->child_04->asset_14 = asset;
    sprite_group_draw_quads_state2_default(resource, 0, mode, 1, depth, 0.0f, 1.0f, 1.0f);
    resource->child_04->asset_14 = saved;
    return depth + 0.05f * (f32)resource->width_08;
}

static inline void draw_number(s16 x, s16 y, s32 value)
{
    const char *digits[10] = {
        "\x82\x4F", "\x82\x50", "\x82\x51", "\x82\x52", "\x82\x53",
        "\x82\x54", "\x82\x55", "\x82\x56", "\x82\x57", "\x82\x58",
    };

    if (value < 10) {
        text_queue_at_position(x, y, digits[value]);
    } else {
        text_queue_number(x, y, value, 0xC002);
    }
}

void level_up_queue_draw(s16 row, LevelUpQueueDrawEntry *entry, s16 side)
{
    s32 icons[6] = { 0x20, 0x21, 0x23, 0x22, 0x24, 0x25 };
    LevelUpQueueDrawRecord *primary_record;
    LevelUpQueueDrawRecord *secondary_record;
    LevelUpQueueDrawObject *primary;
    LevelUpQueueDrawObject *secondary;
    s16 primary_index;
    s16 secondary_index;
    s16 x;
    s16 y;
    f32 depth;
    f32 saved;
    void *asset;

    primary_index = entry->index_08[side];
    secondary_index = entry->kind_04[side];
    primary_record = &battle_results_state->records_370[primary_index];
    secondary_record = &battle_results_state->records_10D0[secondary_index];
    colour_fade_record_step(primary_record);
    colour_fade_record_step(secondary_record);
    primary = &battle_results_state->objects_580[primary_index];
    secondary = &battle_results_state->objects_1190[secondary_index];
    panel_record_step(primary);
    panel_record_step(secondary);
    x = primary->x_04;
    y = primary->y_08;
    depth = entry->value_0C[side];

    if (battle_results_state->queues_EC8[row].shift_08 == 0 &&
        battle_results_state->queues_EC8[row].current_6C[side] == 0) {
        depth = draw_part(0x12, x + 0xAC, row * 0x40 + 0x78 + y, depth);
        asset = primary_record->asset_08;
        depth = draw_swapped(0x13, x + 0xAC, row * 0x40 + 0x78 + y, depth,
                             asset, 0);
        asset = secondary_record->asset_08;
        depth = draw_swapped(0x14, x + 0xAC + (s16)secondary->x_04 + 2,
                             row * 0x40 + 0x78 + y + (s16)secondary->y_08 + 0x13, depth,
                             asset, 1);
        draw_part(0x15, x + 0xAC, row * 0x40 + 0x78 + y, depth);
    } else if (battle_results_state->queues_EC8[row].shift_08 != 0) {
        depth = draw_part(0x3B, x + 0x92, row * 0x40 + 0x78 + y, depth);
        asset = primary_record->asset_08;
        depth = draw_swapped(0x3C, x + 0x92, row * 0x40 + 0x78 + y, depth,
                             asset, 0);
        asset = secondary_record->asset_08;
        depth = draw_swapped(0x3D, x + 0x92 + (s16)secondary->x_04,
                             row * 0x40 + 0x78 + y + (s16)secondary->y_08 + 0x13, depth,
                             asset, 1);
        depth = draw_part(0x3E, x + 0x92, row * 0x40 + 0x78 + y, depth);
        draw_part(icons[battle_results_state->queues_EC8[row].current_6C[side]], x + 0x98,
                  row * 0x40 + 0x76 + y, depth);
    } else {
        depth = draw_part(0x37, x + 0x92, row * 0x40 + 0x78 + y, depth);
        asset = primary_record->asset_08;
        depth = draw_swapped(0x38, x + 0x92, row * 0x40 + 0x78 + y, depth,
                             asset, 0);
        asset = secondary_record->asset_08;
        depth = draw_swapped(0x39, x + 0x92 + (s16)secondary->x_04,
                             row * 0x40 + 0x78 + y + (s16)secondary->y_08 + 0x13, depth,
                             asset, 1);
        depth = draw_part(0x3A, x + 0x92, row * 0x40 + 0x78 + y, depth);
        saved = text_style_get_depth();
        depth += 1.25f;
        text_style_set_depth(depth);
        text_colour_stack_push();
        text_style_set_colour(0xFF160800);
        draw_number(x + 0x98, row * 0x40 + 0x76 + y,
                    battle_results_state->queues_EC8[row].current_6C[side] + 1);
        depth += 1.25f;
        text_style_set_depth(depth);
        text_style_set_colour(0xFF16FF00);
        draw_number(x + 0x97, row * 0x40 + 0x75 + y,
                    battle_results_state->queues_EC8[row].current_6C[side] + 1);
        text_colour_stack_pop(1);
        text_style_set_depth(saved);
    }
}
