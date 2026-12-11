typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCommandStageColorTaskConfig {
    u8 pad_00[0x10];
    s16 first_start_10;
    s16 first_duration_12;
    s16 second_start_14;
    s16 second_duration_16;
    f32 initial_18;
} BattleCommandStageColorTaskConfig;

typedef struct BattleCommandStageColorTaskPayload {
    u16 frame_00;
    u8 pad_02[6];
    f32 step_08;
    BattleCommandStageColorTaskConfig *config_0C;
} BattleCommandStageColorTaskPayload;

typedef struct BattleCommandStageColorTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    BattleCommandStageColorTaskPayload *payload_24;
} BattleCommandStageColorTaskTask;

typedef struct BattleCommandStageColorTaskSharedState {
    u8 pad_00[8];
    u32 flags_08;
    u8 pad_0C[0xC];
    u32 status_18;
    f32 value_1C;
} BattleCommandStageColorTaskSharedState;

typedef struct BattleCommandStageColorTaskTaskGlobals {
    u8 pad_00[0x1C4];
    int active_1C4;
} BattleCommandStageColorTaskTaskGlobals;

extern BattleCommandStageColorTaskSharedState battle_stage_state;
extern BattleCommandStageColorTaskTaskGlobals battle_state;
extern const f32 lbl_80348704;
extern const f32 lbl_80348708;

extern void battle_command_task_abort_check(BattleCommandStageColorTaskConfig *config, u8 *state);

void battle_command_stage_color_task(BattleCommandStageColorTaskTask *task)
{
    BattleCommandStageColorTaskPayload *payload = task->payload_24;

    switch (task->state_19) {
    case 0:
        if (payload->frame_00 < payload->config_0C->first_start_10) {
            break;
        }
        payload->step_08 =
            (lbl_80348704 - payload->config_0C->initial_18) /
            payload->config_0C->first_duration_12;
        {
            u32 shared_flags = battle_stage_state.flags_08 | 0x08000000U;

            battle_stage_state.status_18 = 0xFF;
            battle_stage_state.flags_08 = shared_flags;
            battle_stage_state.value_1C = lbl_80348708;
        }
        task->state_19 = 1;
        /* fall through */
    case 1:
        if (payload->frame_00 >= payload->config_0C->first_start_10 &&
            payload->config_0C->first_duration_12 != 0 &&
            payload->frame_00 <
                payload->config_0C->first_start_10 +
                    payload->config_0C->first_duration_12) {
            battle_stage_state.value_1C += payload->step_08;
        }

        if (payload->frame_00 >= payload->config_0C->second_start_14 &&
            payload->config_0C->second_duration_16 != 0) {
            if (payload->frame_00 == payload->config_0C->second_start_14) {
                payload->step_08 =
                    battle_stage_state.value_1C /
                    payload->config_0C->second_duration_16;
            }
            if (payload->frame_00 <
                payload->config_0C->second_start_14 +
                    payload->config_0C->second_duration_16) {
                battle_stage_state.value_1C -= payload->step_08;
            }
        }

        if (payload->frame_00 >=
                payload->config_0C->first_start_10 +
                    payload->config_0C->first_duration_12 &&
            payload->frame_00 >=
                payload->config_0C->second_start_14 +
                    payload->config_0C->second_duration_16) {
            task->state_19 = 0xFA;
        }
        break;
    case 0xF9:
    case 0xFA:
        battle_stage_state.value_1C = lbl_80348708;
        battle_stage_state.flags_08 &= ~0x08000000U;
        task->flags_18 |= 0x40;
        battle_state.active_1C4--;
        return;
    }

    payload->frame_00++;
    battle_command_task_abort_check(payload->config_0C, &task->state_19);
}
