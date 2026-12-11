typedef float f32;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCharacterDrawWithEffectColourVec {
    f32 x;
    f32 y;
    f32 z;
} BattleCharacterDrawWithEffectColourVec;

typedef struct BattleCharacterDrawWithEffectColourSource {
    u8 pad_00[0x2C];
    u8 *records;
} BattleCharacterDrawWithEffectColourSource;

typedef struct BattleCharacterDrawWithEffectColourData BattleCharacterDrawWithEffectColourData;

typedef union BattleCharacterDrawWithEffectColourWordFloat {
    u32 word;
    f32 floating;
} BattleCharacterDrawWithEffectColourWordFloat;


typedef struct BattleCharacterDrawWithEffectColourBlock {
    BattleCharacterDrawWithEffectColourWordFloat value[15];
} BattleCharacterDrawWithEffectColourBlock;

typedef struct BattleCharacterDrawWithEffectColourObject {
    u8 pad_00[0x10];
    BattleCharacterDrawWithEffectColourSource *source;
    s16 count;
    u8 pad_16[0x12];
    void *transform_x;
    void *transform_y;
    void *transform_z;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    u32 flags;
    u8 state;
    u8 pad_45[7];
    BattleCharacterDrawWithEffectColourData *data;
} BattleCharacterDrawWithEffectColourObject;

struct BattleCharacterDrawWithEffectColourData {
    u8 pad_00[0x5C];
    void *animation;
    u8 pad_60[0x7C];
    void *mode_table;
    u8 pad_e0[8];
    s16 index_e8;
    s16 index_ea;
    u8 pad_ec[0x68];
    void *helper_resource;
    void *resource;
    u8 pad_15C[8];
    BattleCharacterDrawWithEffectColourBlock input;
    BattleCharacterDrawWithEffectColourBlock output;
};

typedef struct BattleCharacterDrawWithEffectColourContext {
    u8 pad_00[0x24];
    BattleCharacterDrawWithEffectColourObject *object;
} BattleCharacterDrawWithEffectColourContext;

typedef struct BattleCharacterDrawWithEffectColourLocal {
    u8 pad_00[8];
    u32 flags;
    f32 limit;
    f32 color_x;
    f32 color_y;
    f32 color_z;
    u8 pad_1C[8];
} BattleCharacterDrawWithEffectColourLocal;

extern const f32 lbl_80348698;
extern const f32 lbl_803486A0;

extern void ninja_records_apply_selection_bitset(u8 *src, u8 *resource, s16 count, u32 *selection, s16 limit);
extern s32 render_texture_select_list(void *resource);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(void *matrix, u32 x, u32 y, u32 z);
extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern void draw_context_init_default(BattleCharacterDrawWithEffectColourLocal *local);
extern void battle_state_set_bit_800(void *resource, BattleCharacterDrawWithEffectColourLocal *local);
extern s32 draw_context_push(BattleCharacterDrawWithEffectColourLocal *local);
extern void battle_object_submit_glow(void *state);
extern void battle_model_dispatch_animation(f32 value, void *resource, void *table, u8 state);
extern void battle_model_dispatch_op2_scalar_alt(f32 value, void *resource, void *table, u8 state);
extern void battle_character_pop_draw_context(void);
extern void render_matrix_pop(void);

void battle_character_draw_with_effect_colour(BattleCharacterDrawWithEffectColourContext *context, void *resource, u8 *source,
                 BattleCharacterDrawWithEffectColourVec *scale, u8 *color, BattleCharacterDrawWithEffectColourVec *position,
                 s32 mode, f32 value, f32 limit, f32 weight)
{
    BattleCharacterDrawWithEffectColourObject *object = context->object;
    BattleCharacterDrawWithEffectColourData *data = object->data;
    u8 saved_state = object->state;
    BattleCharacterDrawWithEffectColourLocal local;

    if (source != 0) {
        ninja_records_apply_selection_bitset(object->source->records, data->resource, object->count,
                    (u32 *)source, 0x100);
    }

    render_texture_select_list(resource);
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_translate(0, position->x, position->y, position->z);
    render_matrix_rotate_zyx(0, (u32)object->transform_x, (u32)object->transform_y,
                (u32)object->transform_z);
    render_matrix_scale(0, object->scale_x * scale->x,
                object->scale_y * scale->y, object->scale_z * scale->z);

    if (data->animation != 0) {
        draw_context_init_default(&local);
        battle_state_set_bit_800(data->helper_resource, &local);
        if (local.limit > limit) {
            local.limit = limit;
        }
        if (color != 0) {
            local.color_x = lbl_80348698 + ((f32)color[1] / 255.0f);
            local.color_y = lbl_80348698 + ((f32)color[2] / 255.0f);
            local.color_z = lbl_80348698 + ((f32)color[3] / 255.0f);
        }

        if (mode != 0) {
            data->output = data->input;
            data->output.value[13].word = ((u32)color[3] << 24) |
                              ((u32)color[2] << 16) |
                              ((u32)color[1] << 8) | 0xFF;
            data->output.value[14].floating = weight;
            data->output.value[12].word = 1;
            battle_object_submit_glow(&data->output);
        }

        if (limit < lbl_803486A0) {
            local.flags |= 0x300;
            object->state = 2;
        }

        if (draw_context_push(&local) != 0) {
            if (((u32 *)((u8 *)data->mode_table + 8))[data->index_ea * 6] & 0x00200000 ||
                ((u32 *)((u8 *)data->mode_table + 8))[data->index_e8 * 6] & 0x00200000) {
                battle_model_dispatch_animation(value, data->resource, data->animation, object->state);
            } else {
                battle_model_dispatch_op2_scalar_alt(value, data->resource, data->animation, object->state);
            }
            battle_character_pop_draw_context();
        }

        if (limit < lbl_803486A0) {
            object->state = saved_state;
        }
    }
    render_matrix_pop();
}
