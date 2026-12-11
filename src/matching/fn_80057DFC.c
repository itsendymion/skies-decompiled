typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleCommandCharaPressTaskVec3 {
    float x;
    float y;
    float z;
} BattleCommandCharaPressTaskVec3;

typedef struct BattleCommandCharaPressTaskConfig {
    u8 pad_00[0x18];
    s16 start_18;
    s16 duration_1A;
    s16 finish_1C;
    s16 curve_start_1E;
    s16 curve_end_20;
    BattleCommandCharaPressTaskVec3 scale_24;
    float rate_30;
    float rate_34;
    float rate_38;
} BattleCommandCharaPressTaskConfig;

typedef struct BattleCommandCharaPressTaskPayload {
    s16 count_00;
    u8 pad_02[0x02];
    void *source_04;
    BattleCommandCharaPressTaskVec3 position_08;
    BattleCommandCharaPressTaskVec3 delta_14;
    BattleCommandCharaPressTaskVec3 target_20;
    s16 curve_tick_2C;
    u8 pad_2E[0x02];
    float rate_30;
    float rate_34;
    float rate_38;
    float curve_scale_3C;
    float curve_value_40;
    u16 curve_count_44;
    u8 pad_46[0x02];
    BattleCommandCharaPressTaskConfig *config_48;
} BattleCommandCharaPressTaskPayload;

typedef struct BattleCommandCharaPressTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandCharaPressTaskPayload *payload_24;
} BattleCommandCharaPressTaskTask;

typedef struct BattleCommandCharaPressTaskResource {
    u8 pad_00[0x34];
    float scale_34;
    float scale_38;
    float scale_3C;
    u8 pad_40[0xAC];
    u32 flags_EC;
} BattleCommandCharaPressTaskResource;

typedef struct BattleCommandCharaPressTaskResolvedInner {
    u8 pad_00[0x34];
    float scale_34;
    float scale_38;
    float scale_3C;
    u8 pad_40[0x0C];
    BattleCommandCharaPressTaskResource *resource_4C;
} BattleCommandCharaPressTaskResolvedInner;

typedef struct BattleCommandCharaPressTaskResolved {
    u8 pad_00[0x24];
    BattleCommandCharaPressTaskResolvedInner *inner_24;
} BattleCommandCharaPressTaskResolved;

typedef struct BattleCommandCharaPressTaskGlobals {
    u8 pad_00[0x1C4];
    int pending_1C4;
} BattleCommandCharaPressTaskGlobals;

extern BattleCommandCharaPressTaskGlobals battle_state;

extern BattleCommandCharaPressTaskResolved *battle_character_resolve_partner(void *source);
extern void battle_vector_subtract(BattleCommandCharaPressTaskVec3 *first, BattleCommandCharaPressTaskVec3 *second,
                        BattleCommandCharaPressTaskVec3 *difference);
extern void battle_vector_add(BattleCommandCharaPressTaskVec3 *source, BattleCommandCharaPressTaskVec3 *destination);
extern void battle_vector_copy(BattleCommandCharaPressTaskVec3 *source, BattleCommandCharaPressTaskVec3 *destination);
extern int oscillation_count_settle_steps(void *curve);
extern void oscillation_after_steps(void *curve, s16 index, float *value);
extern int battle_command_task_abort_check(BattleCommandCharaPressTaskConfig *config, u8 *state);

void battle_command_chara_press_task(BattleCommandCharaPressTaskTask *task) {
    BattleCommandCharaPressTaskPayload *payload = task->payload_24;
    BattleCommandCharaPressTaskResource *resource;
    BattleCommandCharaPressTaskResolved *resolved = battle_character_resolve_partner(payload->source_04);

    if (resolved == 0) {
        task->state_19 = 0xFA;
        resource = 0;
    } else {
        resource = resolved->inner_24->resource_4C;
    }

    switch (task->state_19) {
    case 0:
        payload->target_20.x = resolved->inner_24->scale_34 * payload->config_48->scale_24.x;
        payload->target_20.y = resolved->inner_24->scale_38 * payload->config_48->scale_24.y;
        payload->target_20.z = resolved->inner_24->scale_3C * payload->config_48->scale_24.z;
        battle_vector_copy((BattleCommandCharaPressTaskVec3 *)&resolved->inner_24->scale_34,
                    &payload->position_08);
        battle_vector_subtract(&payload->position_08, &payload->target_20,
                    &payload->delta_14);
        payload->delta_14.x /= payload->config_48->duration_1A;
        payload->delta_14.y /= payload->config_48->duration_1A;
        payload->delta_14.z /= payload->config_48->duration_1A;
        payload->rate_30 = payload->config_48->rate_30;
        payload->rate_34 = payload->config_48->rate_34;
        payload->rate_38 = payload->config_48->rate_38;
        payload->curve_scale_3C = 1.0f;
        payload->curve_value_40 = 0.0f;
        payload->curve_count_44 = oscillation_count_settle_steps(&payload->rate_30);
        if (payload->curve_count_44 > 100) {
            payload->curve_count_44 = 100;
        }
        task->state_19 = 1;
    case 1:
        if (payload->count_00 >= payload->config_48->start_18 &&
            payload->count_00 < payload->config_48->start_18 + payload->config_48->duration_1A) {
            battle_vector_add(&payload->delta_14,
                        (BattleCommandCharaPressTaskVec3 *)&resolved->inner_24->scale_34);
            break;
        }
        if (payload->count_00 < payload->config_48->start_18 + payload->config_48->duration_1A) {
            break;
        }
        task->state_19 = 2;
    case 2:
        if (payload->count_00 == payload->config_48->finish_1C) {
            payload->curve_tick_2C = 0;
            task->state_19 = 4;
        } else {
            break;
        }
    case 4:
        if (payload->curve_tick_2C >= payload->curve_count_44) {
            task->state_19 = 5;
        } else {
            float value;
            oscillation_after_steps(&payload->rate_30, payload->curve_tick_2C, &value);
            resolved->inner_24->scale_38 = payload->position_08.y + value;
        }
        payload->curve_tick_2C++;
        break;
    case 5:
        if (payload->config_48->curve_start_1E < payload->config_48->curve_end_20) {
            if (payload->count_00 <= payload->config_48->curve_end_20) {
                break;
            }
            battle_vector_copy(&payload->position_08,
                        (BattleCommandCharaPressTaskVec3 *)&resolved->inner_24->scale_34);
            task->state_19 = 0xFA;
        } else {
            battle_vector_copy(&payload->position_08,
                        (BattleCommandCharaPressTaskVec3 *)&resolved->inner_24->scale_34);
            task->state_19 = 0xFA;
        }
        break;
    case 0xF9:
        battle_vector_copy(&payload->position_08,
                    (BattleCommandCharaPressTaskVec3 *)&resolved->inner_24->scale_34);
        resource->flags_EC &= ~0x20000000u;
    case 0xFA:
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    if (payload->config_48->curve_start_1E < payload->config_48->curve_end_20) {
        if (payload->count_00 == payload->config_48->curve_start_1E) {
            resource->flags_EC |= 0x20000000u;
        } else if (payload->count_00 == payload->config_48->curve_end_20) {
            resource->flags_EC &= ~0x20000000u;
        }
    }
    payload->count_00++;
    battle_command_task_abort_check(payload->config_48, &task->state_19);
}
