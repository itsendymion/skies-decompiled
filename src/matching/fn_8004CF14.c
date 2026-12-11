typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct BattleShatterTaskParticle {
    u8 pad_00[0x18];
    f32 x_18;
    f32 y_1C;
    f32 z_20;
    f32 dx_24;
    f32 dy_28;
    f32 dz_2C;
    f32 rx_30;
    f32 ry_34;
    f32 rz_38;
} BattleShatterTaskParticle;

typedef struct BattleShatterTaskEmitter {
    s16 counter_00;
    u8 pad_02[0x02];
    u8 vector_04[0x0C];
    f32 rate_10;
    s16 count_14;
    s16 limit_16;
    f32 value_18;
    f32 step_1C;
    u32 count_20;
    BattleShatterTaskParticle *particles_24;
    void *field_28;
    void *resource_2C;
    s32 mode_30;
    u8 record_34[0x04];
} BattleShatterTaskEmitter;

typedef struct BattleShatterTaskPayload {
    void *object_00;
    u8 pad_04[0x04];
    void *context_08;
    u8 pad_0C[0x10];
    u8 transform_1C[0x0C];
    s32 angle_28;
    s32 angle_2C;
    s32 angle_30;
    u8 vector_34[0x18];
    BattleShatterTaskEmitter *emitter_4C;
    void *resource_50;
    s32 marker_54;
} BattleShatterTaskPayload;

typedef struct BattleShatterTaskNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleShatterTaskPayload *payload_24;
} BattleShatterTaskNode;

typedef struct {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleShatterTaskGlobals;

extern BattleShatterTaskGlobals battle_state;

extern void battle_mld_add_reference(void *resource);
extern void battle_mld_file_id_release(void *resource);
extern void battle_fragments_build_from_model(void *counts, void *object, void *transform, s32 *angles, void *vector, void *field);
extern void battle_fragments_set_scatter_directions(void *counts, void *transform, void *vector, void *field);
extern void arena_free_list0_clone(void *resource);
extern s32 game_rand(void);
extern void battle_fragment_spawn_falling_piece(BattleShatterTaskNode *node, s16 index, s32 mode, void *record);
extern void render_texture_select_list(void *context);
extern void draw_context_init_default(void *context);
extern s32 draw_context_push(void *context);
extern void battle_fragments_draw(f32 value, void *counts);
extern void battle_character_pop_draw_context(void);
extern void battle_fragments_free(void *counts);
extern void battle_command_task_abort_check(void *record, u8 *state);

void battle_shatter_task(BattleShatterTaskNode *node)
{
    BattleShatterTaskPayload *payload = node->payload_24;
    BattleShatterTaskEmitter *emitter = payload->emitter_4C;
    s32 angles[3];
    s16 index;
    u32 i;
    BattleShatterTaskParticle *particle;
    f32 rate;

    switch (node->state_19) {
    case 0:
        battle_mld_add_reference(emitter->resource_2C);
        node->state_19 = 1;
        node->payload_24->resource_50 = emitter->resource_2C;
        node->payload_24->marker_54 = -1;
        /* fall through */
    case 1:
        node->state_19 = 3;
        {
            s16 count = emitter->count_14;
            if (count != 0) {
                emitter->step_1C = (1.0f + emitter->value_18) / (f32)count;
            }
        }
        angles[0] = (s32)(182.04445f * (f32)payload->angle_28);
        angles[1] = (s32)(182.04445f * (f32)payload->angle_2C);
        angles[2] = (s32)(182.04445f * (f32)payload->angle_30);
        battle_fragments_build_from_model(&emitter->count_20, payload->object_00, payload->transform_1C, angles, payload->vector_34, emitter->field_28);
        battle_fragments_set_scatter_directions(&emitter->count_20, payload->transform_1C, emitter->vector_04, emitter->field_28);
        if (emitter->field_28 != 0) {
            arena_free_list0_clone(emitter->field_28);
        }
        for (index = 0; (u32)index < emitter->count_20; index++) {
            if (game_rand() % 4 == 0) {
                battle_fragment_spawn_falling_piece(node, index, emitter->mode_30, emitter->record_34);
            }
        }
        break;
    case 3:
        if (emitter->counter_00 >= emitter->limit_16) {
            if (emitter->count_14 != 0) {
                emitter->value_18 -= emitter->step_1C;
                if (emitter->value_18 <= -1.0f) {
                    emitter->value_18 = -1.0f;
                    node->state_19 = 250;
                }
            } else {
                node->state_19 = 250;
            }
        }
        render_texture_select_list(payload->context_08);
        i = 0;
        rate = emitter->rate_10;
        particle = emitter->particles_24;
        if (emitter->mode_30 != 0) {
            for (; i < emitter->count_20; i++, particle++) {
                particle->dy_28 += rate;
                particle->x_18 += particle->dx_24;
                particle->y_1C += particle->dy_28;
                particle->z_20 += particle->dz_2C;
                particle->rx_30 += (f32)(s32)(182.04445f * (10.0f * particle->dx_24));
                particle->ry_34 += (f32)(s32)(182.04445f * (10.0f * particle->dy_28));
                particle->rz_38 += (f32)(s32)(182.04445f * (10.0f * particle->dz_2C));
            }
        } else {
            for (; i < emitter->count_20; i++, particle++) {
                particle->dy_28 += rate;
                particle->x_18 += particle->dx_24;
                particle->y_1C += particle->dy_28;
                particle->z_20 += particle->dz_2C;
            }
        }
        {
            struct {
                u32 words[11];
            } context;

            draw_context_init_default(&context);
            if (draw_context_push(&context) != 0) {
                battle_fragments_draw(emitter->value_18, &emitter->count_20);
                battle_character_pop_draw_context();
            }
        }
        break;
    case 249:
    case 250:
        battle_mld_file_id_release(emitter->resource_2C);
        battle_fragments_free(&emitter->count_20);
        arena_free_list0_clone(emitter);
        node->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    emitter->counter_00++;
    battle_command_task_abort_check(emitter->record_34, &node->state_19);
}
