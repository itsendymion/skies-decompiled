typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn80057DFCVec3 {
    float x;
    float y;
    float z;
} Fn80057DFCVec3;

typedef struct Fn80057DFCConfig {
    u8 pad_00[0x18];
    s16 start_18;
    s16 duration_1A;
    s16 finish_1C;
    s16 curve_start_1E;
    s16 curve_end_20;
    Fn80057DFCVec3 scale_24;
    float rate_30;
    float rate_34;
    float rate_38;
} Fn80057DFCConfig;

typedef struct Fn80057DFCPayload {
    s16 count_00;
    u8 pad_02[0x02];
    void *source_04;
    Fn80057DFCVec3 position_08;
    Fn80057DFCVec3 delta_14;
    Fn80057DFCVec3 target_20;
    s16 curve_tick_2C;
    u8 pad_2E[0x02];
    float rate_30;
    float rate_34;
    float rate_38;
    float curve_scale_3C;
    float curve_value_40;
    u16 curve_count_44;
    u8 pad_46[0x02];
    Fn80057DFCConfig *config_48;
} Fn80057DFCPayload;

typedef struct Fn80057DFCTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn80057DFCPayload *payload_24;
} Fn80057DFCTask;

typedef struct Fn80057DFCResource {
    u8 pad_00[0x34];
    float scale_34;
    float scale_38;
    float scale_3C;
    u8 pad_40[0xAC];
    u32 flags_EC;
} Fn80057DFCResource;

typedef struct Fn80057DFCResolvedInner {
    u8 pad_00[0x34];
    float scale_34;
    float scale_38;
    float scale_3C;
    u8 pad_40[0x0C];
    Fn80057DFCResource *resource_4C;
} Fn80057DFCResolvedInner;

typedef struct Fn80057DFCResolved {
    u8 pad_00[0x24];
    Fn80057DFCResolvedInner *inner_24;
} Fn80057DFCResolved;

typedef struct Fn80057DFCGlobals {
    u8 pad_00[0x1C4];
    int pending_1C4;
} Fn80057DFCGlobals;

extern Fn80057DFCGlobals battle_state;

extern Fn80057DFCResolved *battle_character_resolve_partner(void *source);
extern void battle_vector_subtract(Fn80057DFCVec3 *first, Fn80057DFCVec3 *second,
                        Fn80057DFCVec3 *difference);
extern void battle_vector_add(Fn80057DFCVec3 *source, Fn80057DFCVec3 *destination);
extern void battle_vector_copy(Fn80057DFCVec3 *source, Fn80057DFCVec3 *destination);
extern int oscillation_count_settle_steps(void *curve);
extern void oscillation_after_steps(void *curve, s16 index, float *value);
extern int battle_command_task_abort_check(Fn80057DFCConfig *config, u8 *state);

void battle_command_chara_press_task(Fn80057DFCTask *task) {
    Fn80057DFCPayload *payload = task->payload_24;
    Fn80057DFCResource *resource;
    Fn80057DFCResolved *resolved = battle_character_resolve_partner(payload->source_04);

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
        battle_vector_copy((Fn80057DFCVec3 *)&resolved->inner_24->scale_34,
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
                        (Fn80057DFCVec3 *)&resolved->inner_24->scale_34);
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
                        (Fn80057DFCVec3 *)&resolved->inner_24->scale_34);
            task->state_19 = 0xFA;
        } else {
            battle_vector_copy(&payload->position_08,
                        (Fn80057DFCVec3 *)&resolved->inner_24->scale_34);
            task->state_19 = 0xFA;
        }
        break;
    case 0xF9:
        battle_vector_copy(&payload->position_08,
                    (Fn80057DFCVec3 *)&resolved->inner_24->scale_34);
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
