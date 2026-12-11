typedef unsigned char u8;
typedef float f32;

typedef struct BattleCommandTaskSharedCountdownTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
} BattleCommandTaskSharedCountdownTask;

typedef struct BattleCommandTaskSharedCountdownSharedState {
    u8 pad_00[0x28];
    f32 value_28;
} BattleCommandTaskSharedCountdownSharedState;

extern BattleCommandTaskSharedCountdownSharedState *battle_cut_record;
extern const f32 lbl_80348900;

void battle_command_task_shared_countdown(BattleCommandTaskSharedCountdownTask *task)
{
    switch (task->state_19) {
    case 0:
        task->state_19 = 1;
        /* fall through */
    case 1:
        battle_cut_record->value_28 -= lbl_80348900;
        if (battle_cut_record->value_28 <= 0.0f) {
            battle_cut_record->value_28 = 0.0f;
            task->state_19 = 3;
        }
        break;
    case 2:
        task->state_19 = 3;
        break;
    case 3:
        task->flags_18 |= 0x40;
        break;
    default:
        break;
    }
}
