typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCommandReviveStopTaskResource {
    u8 pad_00[0x14];
    s16 threshold_14;
    s16 threshold_16;
} BattleCommandReviveStopTaskResource;

typedef struct BattleCommandReviveStopTaskPayload {
    u8 pad_00[0x04];
    s16 count_04;
    u8 pad_06[0x02];
    BattleCommandReviveStopTaskResource *resource_08;
} BattleCommandReviveStopTaskPayload;

typedef struct BattleCommandReviveStopTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandReviveStopTaskPayload *payload_24;
} BattleCommandReviveStopTaskTask;

typedef struct BattleCommandReviveStopTaskGlobals {
    u8 pad_00[0x6C];
    u32 flags_6C;
    u8 pad_70[0x154];
    s32 pending_1C4;
} BattleCommandReviveStopTaskGlobals;

extern BattleCommandReviveStopTaskGlobals battle_state;
extern void battle_command_task_abort_check(BattleCommandReviveStopTaskResource *resource, u8 *state);

void battle_command_revive_stop_task(BattleCommandReviveStopTaskTask *task) {
    BattleCommandReviveStopTaskPayload *payload = task->payload_24;

    switch (task->state_19) {
    case 0:
        if (payload->count_04 >= payload->resource_08->threshold_14) {
            battle_state.flags_6C |= 0x100;
            task->state_19 = 1;
        }
        break;
    case 1:
        if (payload->count_04 >= payload->resource_08->threshold_16) {
            battle_state.flags_6C &= ~0x100u;
            task->state_19 = 0xFA;
        }
        break;
    case 0xF9:
        battle_state.flags_6C &= ~0x100u;
        /* fall through */
    case 0xFA:
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    payload->count_04++;
    battle_command_task_abort_check(payload->resource_08, &task->state_19);
}
