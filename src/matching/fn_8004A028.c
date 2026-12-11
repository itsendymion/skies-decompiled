typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleCommandTaskFourTimedActionsPayload {
    u16 count_00;
    u8 pad_02[0x12];
    u16 threshold_14;
    u16 action_16;
    u16 threshold_18;
    u16 action_1A;
    u16 threshold_1C;
    u16 action_1E;
    u16 threshold_20;
    u16 action_22;
    u16 flags_24;
} BattleCommandTaskFourTimedActionsPayload;

typedef struct BattleCommandTaskFourTimedActionsTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandTaskFourTimedActionsPayload *payload_24;
} BattleCommandTaskFourTimedActionsTask;

typedef struct BattleCommandTaskFourTimedActionsGlobals {
    u8 pad_00[0x6C];
    u32 flags_6C;
    u8 pad_70[0x154];
    int pending_1C4;
} BattleCommandTaskFourTimedActionsGlobals;

extern BattleCommandTaskFourTimedActionsGlobals battle_state;
extern void battle_stage_start_fade_bit29(u32 value);
extern void battle_stage_start_fade_bit31(u32 value);
extern void battle_stage_start_fade_bit28(u32 value);
extern void battle_stage_start_fade_bit30(u32 value);
extern void battle_stage_set_flag_1000000(int enable);
extern void battle_stage_set_flag_4000000(int enable);
extern void battle_stage_fades_reset(void);
extern void battle_command_task_abort_check(void *resource, u8 *state);

void battle_command_task_four_timed_actions(BattleCommandTaskFourTimedActionsTask *task) {
    u32 flags;
    signed char update = 0;

    if ((task->payload_24->flags_24 & 0x8000) != 0) {
        flags = battle_state.flags_6C;
        if ((flags & 0x08000000) != 0) {
            if (task->payload_24->count_00 > task->payload_24->threshold_14 &&
                task->payload_24->count_00 > task->payload_24->threshold_18) {
                task->flags_18 |= 0x40;
                return;
            }
        }
        if ((flags & 0x04000000) != 0) {
            task->flags_18 |= 0x40;
            return;
        } else if ((flags & 0x02000000) != 0) {
            update = 1;
        }
    }

    switch (task->state_19) {
    case 0:
        if (update == 0) {
            if (task->payload_24->threshold_14 == task->payload_24->count_00 &&
                task->payload_24->action_16 != 0) {
                battle_stage_start_fade_bit29(task->payload_24->action_16);
            }
            if (task->payload_24->threshold_18 == task->payload_24->count_00 &&
                task->payload_24->action_1A != 0) {
                battle_stage_start_fade_bit31(task->payload_24->action_1A);
                battle_stage_set_flag_4000000(1);
            }
        }
        if (task->payload_24->threshold_1C == task->payload_24->count_00 &&
            task->payload_24->action_1E != 0) {
            battle_stage_start_fade_bit28(task->payload_24->action_1E);
        }
        if (task->payload_24->threshold_20 == task->payload_24->count_00 &&
            task->payload_24->action_22 != 0) {
            battle_stage_start_fade_bit30(task->payload_24->action_22);
            battle_stage_set_flag_4000000(0);
        }
        if ((task->payload_24->flags_24 & 0x4000) != 0) {
            battle_stage_set_flag_1000000(1);
        }
        if (task->payload_24->count_00 > task->payload_24->threshold_14 &&
            task->payload_24->count_00 > task->payload_24->threshold_18 &&
            task->payload_24->count_00 >
                task->payload_24->threshold_1C + task->payload_24->action_1E &&
            task->payload_24->count_00 >
                task->payload_24->threshold_20 + task->payload_24->action_22) {
            task->state_19 = 0xFA;
        }
        break;
    case 0xF9:
        battle_stage_fades_reset();
        /* fall through */
    case 0xFA:
        if ((task->payload_24->flags_24 & 0x4000) != 0) {
            battle_stage_set_flag_1000000(0);
        }
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    task->payload_24->count_00++;
    battle_command_task_abort_check((u8 *)task->payload_24 + 4, &task->state_19);
}
