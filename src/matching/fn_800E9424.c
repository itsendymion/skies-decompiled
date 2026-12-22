typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleResultsDrawExperienceRowPayload {
    u8 pad_00[4];
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x60];
} BattleResultsDrawExperienceRowPayload;

typedef struct BattleResultsDrawExperienceRowSprite {
    u8 pad_00[8];
    u32 width_08;
    u8 pad_0C[8];
    f32 x_14;
    f32 y_18;
} BattleResultsDrawExperienceRowSprite;

typedef struct BattleResultsDrawExperienceRowFade {
    u8 pad_00[0x18];
} BattleResultsDrawExperienceRowFade;

typedef struct BattleResultsDrawExperienceRowState {
    u8 pad_0000[0x370];
    BattleResultsDrawExperienceRowFade fades_0370[0x16];
    BattleResultsDrawExperienceRowPayload payloads_0580[0x16];
    u8 pad_0EC8[0x730];
    u8 sprites_15F8[4];
} BattleResultsDrawExperienceRowState;

extern BattleResultsDrawExperienceRowState *battle_results_state;
extern const char battle_results_draw_experience_row_text1[11];
extern const char battle_results_draw_experience_row_text2[5];
extern const char battle_results_draw_experience_row_text3[8];

extern f32 text_style_get_depth(void);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void colour_fade_record_step(void *fade);
extern void panel_record_step(BattleResultsDrawExperienceRowPayload *payload);
extern BattleResultsDrawExperienceRowSprite *sprite_file_find_group(void *table, s32 index);
extern void sprite_group_draw_quads_state2_default(BattleResultsDrawExperienceRowSprite *sprite, s32 arg1, s32 arg2, s32 arg3, f32 value0, f32 value1, f32 value2, f32 value3);
extern void text_style_set_depth(f32 value);
extern void text_queue_at_position(s16 x, s32 y, const char *text);
extern void text_queue_number(s16 x, s16 y, s32 value, s32 format);
extern void text_colour_stack_pop(s32 amount);

void battle_results_draw_experience_row(s16 row, s32 total, s32 next, s16 slot, f32 scale)
{
    f32 saved;
    BattleResultsDrawExperienceRowSprite *sprite;
    s16 x;
    s16 y;
    s16 line;
    s32 text_y1;
    s32 text_y2;
    s16 text_x;
    s16 num_x;
    s16 num_y;
    BattleResultsDrawExperienceRowPayload *payload;

    saved = text_style_get_depth();
    text_colour_stack_push();
    text_style_set_colour(0xFF160800);
    colour_fade_record_step(&battle_results_state->fades_0370[slot]);
    payload = &battle_results_state->payloads_0580[slot];
    panel_record_step(payload);
    x = payload->x_04;
    y = payload->y_08;
    sprite = sprite_file_find_group(battle_results_state->sprites_15F8, 9);
    sprite->x_14 = (f32)(x + 0x148);
    sprite->y_18 = (f32)(y + (row * 64 + 0x58));
    sprite_group_draw_quads_state2_default(sprite, 0, 0, 1, scale, 0.0f, 1.0f, 1.0f);
    scale = 0.05f * (f32)sprite->width_08 + scale;
    sprite = sprite_file_find_group(battle_results_state->sprites_15F8, 0x16);
    sprite->x_14 = (f32)(x + 0x148);
    sprite->y_18 = (f32)(y + (row * 64 + 0x58));
    sprite_group_draw_quads_state2_default(sprite, 0, 0, 1, scale, 0.0f, 1.0f, 1.0f);
    text_style_set_depth(0.05f * (f32)sprite->width_08 + scale);
    line = row * 64;
    text_x = x + 0x160;
    text_y1 = y + (line + 0x5E);
    text_queue_at_position(text_x, (s16)text_y1, battle_results_draw_experience_row_text1);
    text_y2 = y + (line + 0x76);
    text_queue_at_position(text_x, (s16)text_y2, battle_results_draw_experience_row_text2);
    text_queue_number((s16)(x + 0x1F8), (s16)text_y1, total, 0xC008);
    num_x = x + 0x204;
    num_y = text_y2;
    if (next >= 0) {
        text_queue_number(num_x, num_y, next, 0xC007);
    } else {
        text_queue_at_position(num_x, num_y, battle_results_draw_experience_row_text3);
    }
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
