typedef struct Vec3 { float x, y, z; } Vec3;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef float f32;

typedef struct BattleStageDrawFadedContext {
    u32 flags_00;
    u32 word_04;
    u32 flags_08;
    f32 value_0C;
    f32 value_10;
    f32 value_14;
    f32 value_18;
    u32 word_1C;
    u32 word_20;
    u32 word_24;
} BattleStageDrawFadedContext;

typedef struct BattleStageDrawFadedSubObject {
    char pad_00[8];
    f32 x;
    f32 y;
    f32 z;
    char pad_14[0x18];
    struct BattleStageDrawFadedSubObject *field_2C;
} BattleStageDrawFadedSubObject;

typedef struct BattleStageDrawFadedObject {
    BattleStageDrawFadedSubObject *field_00;
    char pad_04[4];
    void *field_08;
} BattleStageDrawFadedObject;

typedef struct BattleStageDrawFadedWork {
    char pad_00[0x0C];
    f32 value_0C;
    f32 value_10;
    f32 value_14;
    f32 value_18;
    f32 value_1C;
    f32 value_20;
    f32 value_24;
    f32 value_28;
    char pad_2C[0x14];
    int field_40;
    u32 field_44;
    f32 value_48;
    void *field_4C;
    int flags_50;
} BattleStageDrawFadedWork;

typedef struct BattleStageDrawFadedInner {
    BattleStageDrawFadedSubObject *object;
    char pad_04[4];
    void *field_08;
    char pad_0C[0xC];
    s16 kind_18;
    char pad_1A[2];
    f32 x, y, z;
    char pad_28[0x1C];
    u8 kind_44;
    char pad_45[7];
    BattleStageDrawFadedWork *work;
} BattleStageDrawFadedInner;

typedef struct BattleStageDrawFadedState {
    char pad_00[0x18];
    u8 flags;
    u8 state;
    char pad_1A[0x0A];
    BattleStageDrawFadedInner *inner;
} BattleStageDrawFadedState;

typedef struct BattleStageDrawFadedGlobal {
    u16 sequence;
    char pad_02[6];
    u32 flags;
    char pad_0C[0xC];
    u32 field_18;
    f32 value_1C;
} BattleStageDrawFadedGlobal;

extern BattleStageDrawFadedGlobal battle_stage_state;

extern int battle_model_fade_channel_step(BattleStageDrawFadedState *state, s16 mode);
extern void draw_context_init_default(BattleStageDrawFadedContext *context);
extern int draw_context_push(BattleStageDrawFadedContext *context);
extern int battle_object_operation_return_one(void *object, BattleStageDrawFadedSubObject **output);
extern int battle_stage_edge_approach_factor(Vec3 *vector, f32 *out, u8 mode);
extern void battle_model_tree_fade_vertex_alpha(void *field, void *object, f32 fade);
extern void battle_stage_object_draw(BattleStageDrawFadedInner *object);
extern int battle_render_get_secondary_mode(void);
extern void battle_render_set_secondary_mode(int value);
extern void battle_character_pop_draw_context(void);
extern void battle_object_submit_glow(void *work);
extern int render_texture_select_list(void *value);
extern void fog_turn_off(void);

void battle_stage_draw_faded(BattleStageDrawFadedState *state)
{
    BattleStageDrawFadedInner *inner;
    BattleStageDrawFadedWork *work;
    int visible;
    int collision;
    BattleStageDrawFadedContext context;
    Vec3 position;
    Vec3 world;
    BattleStageDrawFadedSubObject *target;
    f32 amount;

    collision = 0;
    inner = state->inner;
    work = inner->work;
    switch (state->state) {
    case 0:
        state->state = 1;
        work->value_0C = 0.0f;
        break;
    case 1:
        state->state = 2;
        break;
    default:
        draw_context_init_default(&context);
        inner->kind_44 = 2;
        context.flags_00 |= 0x800;
        context.flags_08 |= 0x100;
        if (0.0f != work->value_10)
            context.flags_08 |= 0x800;
        visible = battle_model_fade_channel_step(state, 1);
        if (!(battle_stage_state.flags & 0x01000000)) {
            if (battle_stage_state.flags & 0x08000000) {
                work->field_40 = 1;
                work->field_44 = battle_stage_state.field_18;
                work->value_48 = battle_stage_state.value_1C;
            } else {
                work->field_40 = 0;
                work->value_48 = 0.0f;
            }
        }
        if (!(battle_stage_state.flags & 0x04000000)) {
            u8 mode;
            /* Retail keeps world at sp+0x10..0x18 (stfs after the sums) yet schedules the
             * target loads freely around those stores: world is read through a local
             * view whose address never escapes (as point_rotate_about_xz; standing allowance). */
            Vec3 *view = &world;
            battle_object_operation_return_one(inner->object, &target);
            mode = 4;
            world.x = inner->object->field_2C->x + (inner->x + inner->object->x);
            world.y = inner->object->field_2C->y + (inner->y + inner->object->y);
            world.z = inner->object->field_2C->z + (inner->z + inner->object->z);
            position.x = target->x + view->x;
            position.y = target->y + view->y;
            position.z = target->z + view->z;
            if (inner->kind_18 != 14) mode = (u8)(inner->kind_18 - 9);
            if (battle_stage_edge_approach_factor(&position, &amount, mode)) {
                if (battle_stage_state.sequence == 32) return;
                if (battle_stage_state.sequence == 63) return;
                collision = 1;
                if (!(battle_stage_state.flags & 0x01000000)) {
                    if (battle_stage_state.flags & 0x40000000) {
                        if (amount < work->value_10) {
                            work->value_10 = amount;
                            battle_stage_state.flags &= ~0x40000000U;
                        }
                    } else work->value_10 = amount;
                }
                work->value_10 = amount;
                if (work->value_10 <= -1.0f) {
                    work->value_10 = -1.0f;
                    visible = 0;
                }
            } else work->value_10 = 0.0f;
        }
        if (!(battle_stage_state.flags & 0x01000000) && (work->flags_50 & 0x40000000)) {
            if (0.0f == work->value_10) {
                if (work->flags_50 & 0x20000000) {
                    battle_model_tree_fade_vertex_alpha(work->field_4C, inner->object, work->value_10);
                    work->flags_50 &= ~0x20000000U;
                }
            } else if (work->value_10 < 0.0f && work->value_10 > -1.0f) {
                battle_model_tree_fade_vertex_alpha(work->field_4C, inner->object, work->value_10);
                work->flags_50 |= 0x20000000;
            }
        }
        context.value_0C = work->value_10;
        context.value_10 = work->value_14;
        context.value_14 = work->value_18;
        context.value_18 = work->value_1C;
        if (context.value_0C <= -1.0f) visible = 0;
        if (work->field_40 && visible == 1) battle_object_submit_glow(&work->value_10);
        if (visible == 1 && draw_context_push(&context)) {
            int mode = battle_render_get_secondary_mode();
            if (!collision) {
                u16 value = battle_stage_state.sequence;
                if (value == 15 || value == 16 || value == 26 || value == 31)
                    battle_render_set_secondary_mode(0x08004000);
                else if (value == 3) battle_render_set_secondary_mode(0x08200000);
                else if (value == 30) battle_render_set_secondary_mode(0x10008000);
                else battle_render_set_secondary_mode(0x08000000);
            } else {
                u16 value = battle_stage_state.sequence;
                if (value == 53) battle_render_set_secondary_mode(0x08000000);
                else if (value == 137) battle_render_set_secondary_mode(0x08000000);
                else battle_render_set_secondary_mode(0x80004000);
            }
            render_texture_select_list(inner->field_08);
            battle_stage_object_draw(inner);
            battle_character_pop_draw_context();
            battle_render_set_secondary_mode(mode);
        }
        break;
    }
    fog_turn_off();
}
