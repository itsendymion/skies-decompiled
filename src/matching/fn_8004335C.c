typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    char pad0[0x6];
    s16 flags;
} BattleFallingModelPieceTaskCallback;

typedef struct {
    s16 current;
    s16 start;
    s16 end;
    char pad6[2];
    f32 value8;
    f32 valueC;
    f32 value10;
    f32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    f32 value24;
    f32 value28;
    f32 step2C;
    f32 scale30;
    char pad34[4];
    void *resource38;
    char pad3C[4];
    u32 flags40;
    u8 phase44;
    u8 phaseLimit45;
    s16 bounce46;
    s16 bounceLimit48;
    char pad4A[2];
    u32 effect4C;
    void *object50;
    char pad54[0x78];
    s16 tickCC;
    char padCE[2];
    s32 resourceD0;
    s32 enabledD4;
    BattleFallingModelPieceTaskCallback callbackD8;
} BattleFallingModelPieceTaskState;

typedef struct {
    char pad0[0x18];
    u8 flags;
    u8 state;
    char pad1A[0xA];
    struct BattleFallingModelPieceTaskPayload *payload;
} BattleFallingModelPieceTaskTask;

typedef struct BattleFallingModelPieceTaskPayload {
    char pad0[0x20];
    Vec3f vector20;
    char pad2C[0x20];
    BattleFallingModelPieceTaskState *state4C;
    void *resource50;
    s32 resource54;
} BattleFallingModelPieceTaskPayload;

typedef struct {
    char pad0[0x18];
    Vec3f position18;
    char pad24[0xC];
    f32 output30;
    f32 output34;
    f32 output38;
} BattleFallingModelPieceTaskObject;

typedef struct {
    char pad0[0x1C4];
    s32 queued;
} BattleFallingModelPieceTaskGlobals;

extern BattleFallingModelPieceTaskGlobals battle_state;
extern const f32 lbl_8034865C;
extern const f32 lbl_80348684;
extern void *battle_mld_add_reference(s32 count);
extern void *battle_mld_file_id_release(s32 count);
extern void battle_vector_copy(f32 *source, f32 *destination);
extern int float_store_zero_return_one(Vec3f *vector, f32 value1, f32 value2);
extern void render_texture_select_list(void *resource);
extern void draw_context_init_default(void *record);
extern int draw_context_push(void *record);
extern void battle_fragments_draw(f32 *value, f32 amount);
extern void battle_character_pop_draw_context(void);
extern void arena_free_list0_clone(void *resource);
extern int battle_command_task_abort_check(BattleFallingModelPieceTaskCallback *callback, u8 *state);

void battle_falling_model_piece_task(BattleFallingModelPieceTaskTask *task) {
    BattleFallingModelPieceTaskPayload *payload = task->payload;
    BattleFallingModelPieceTaskState *state = payload->state4C;

    switch (task->state) {
    case 0:
        battle_mld_add_reference(state->resourceD0);
        task->state = 1;
        task->payload->resource50 = (void *)state->resourceD0;
        task->payload->resource54 = -1;
        /* fall through */
    case 1:
        if (state->current < state->start) {
            break;
        }
        task->state = 2;
        battle_vector_copy(&state->value14, &state->value20);
        /* fall through */
    case 2:
        state->value8 += state->value20;
        state->valueC += state->value24;
        state->value10 += state->value28;
        if (state->flags40 & 0x04000000) {
            state->value24 += state->step2C;
        } else {
            state->value20 *= state->scale30;
            state->value24 += state->step2C;
            state->value28 *= state->scale30;
        }

        if (state->current >= state->end) {
            if (state->phase44 <= state->phaseLimit45) {
                state->phase44 = 0;
                task->state = 0xFA;
            } else {
                state->phase44 -= state->phaseLimit45;
            }
        }

        if (state->flags40 & 0x04000000) {
            if (state->flags40 & 0x80000000) {
                float_store_zero_return_one(&payload->vector20, state->value8, state->value10);
                if (payload->vector20.x >= state->valueC) {
                    state->value20 *= state->scale30;
                    state->value28 *= state->scale30;
                    state->valueC = payload->vector20.x;
                    state->value18 *= state->scale30;
                    state->value24 = state->value18;
                    if (state->value24 < 0.000030517578125f) {
                        state->value24 *= -1.0f;
                    }
                    state->bounce46++;
                }
            }
            battle_vector_copy(&state->value8, &((BattleFallingModelPieceTaskObject *)state->object50)->position18.x);
            if (state->enabledD4 != 0) {
                f32 scale = lbl_80348684;
                f32 factor = lbl_8034865C;
                ((BattleFallingModelPieceTaskObject *)state->object50)->output30 +=
                    (f32)(s32)(factor * (scale * state->value20));
                ((BattleFallingModelPieceTaskObject *)state->object50)->output34 +=
                    (f32)(s32)(factor * (scale * state->value24));
                ((BattleFallingModelPieceTaskObject *)state->object50)->output38 +=
                    (f32)(s32)(factor * (scale * state->value28));
            }
            {
                u32 record[10];
                render_texture_select_list(state->resource38);
                draw_context_init_default(record);
                if (draw_context_push(record) != 0) {
                    f32 amount = ((f32)state->phase44 + -255.0f) / 255.0f;
                    battle_fragments_draw((f32 *)&state->effect4C, amount);
                    battle_character_pop_draw_context();
                }
            }
        }
        state->tickCC++;
        break;
    case 0xF9:
    case 0xFA:
        battle_mld_file_id_release(state->resourceD0);
        arena_free_list0_clone(state);
        task->flags |= 0x40;
        battle_state.queued--;
        return;
    default:
        break;
    }

    state->current++;
    if (state->flags40 & 0x20000000) {
        if (state->bounce46 >= state->bounceLimit48) {
            state->current = state->end;
        }
    }
    battle_command_task_abort_check(&state->callbackD8, &task->state);
}
