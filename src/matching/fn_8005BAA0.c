typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCommandMotionPause2TaskResource {
    u8 pad_00[0x3C];
    u32 flags_3C;
} BattleCommandMotionPause2TaskResource;

typedef struct BattleCommandMotionPause2TaskConfig {
    u8 pad_00[0x06];
    s16 flags_06;
    int helper_08;
} BattleCommandMotionPause2TaskConfig;

typedef struct BattleCommandMotionPause2TaskPayload {
    s16 count_00;
    u8 pad_02[0x16];
    BattleCommandMotionPause2TaskResource *resource_18;
    u8 pad_1C[0x38];
    BattleCommandMotionPause2TaskConfig config_54;
    u8 pad_60[0x08];
    s16 threshold_68;
    s16 threshold_6A;
} BattleCommandMotionPause2TaskPayload;

typedef struct BattleCommandMotionPause2TaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandMotionPause2TaskPayload *payload_24;
} BattleCommandMotionPause2TaskTask;

typedef struct BattleCommandMotionPause2TaskGlobals {
    u8 pad_00[0x1C4];
    int pending_1C4;
} BattleCommandMotionPause2TaskGlobals;

extern BattleCommandMotionPause2TaskGlobals battle_state;
extern void battle_command_task_abort_check(BattleCommandMotionPause2TaskConfig *config, u8 *state);
extern int battle_mld_add_reference(int count);
extern void battle_mld_file_id_release(int count);

void battle_command_motion_pause2_task(BattleCommandMotionPause2TaskTask *task) {
    BattleCommandMotionPause2TaskPayload *payload = task->payload_24;

    switch (task->state_19) {
    case 0:
        battle_mld_add_reference(payload->config_54.helper_08);
        task->state_19 = 1;
        /* fall through */
    case 1:
        if (payload->count_00 < payload->threshold_68) {
            break;
        }
        payload->resource_18->flags_3C |= 0x40000000;
        task->state_19 = 2;
        /* fall through */
    case 2:
        if (payload->count_00 >= payload->threshold_6A) {
            payload->resource_18->flags_3C &= ~0x40000000u;
            task->state_19 = 0xFA;
        }
        break;
    case 0xF9:
        payload->resource_18->flags_3C &= ~0x40000000u;
        /* fall through */
    case 0xFA:
        battle_mld_file_id_release(payload->config_54.helper_08);
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    payload->count_00++;
    battle_command_task_abort_check(&payload->config_54, &task->state_19);
}
