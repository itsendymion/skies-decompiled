typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattlePhaseWaitState {
    u32 field_00;
    u32 flags_04;
} BattlePhaseWaitState;

typedef struct BattlePhaseWaitObject {
    u8 reserved_00[0x24];
    BattlePhaseWaitState *state_24;
} BattlePhaseWaitObject;

extern BattlePhaseWaitObject *battle_piece_tasks[];
extern u8 acting_battle_slot;
extern s32 current_battle_phase_step;
extern s32 current_battle_phase;

extern void battle_pending_flag_task_start_unless_blocked(void);

void battle_phase_wait(void)
{
    BattlePhaseWaitObject *object;

    object = battle_piece_tasks[(s8)acting_battle_slot];
    if (object == 0) {
        current_battle_phase = 5;
        current_battle_phase_step = 0;
        battle_pending_flag_task_start_unless_blocked();
    } else if ((object->state_24->flags_04 & 0x13) != 0) {
        current_battle_phase = 5;
        current_battle_phase_step = 0;
        battle_pending_flag_task_start_unless_blocked();
    }
}
