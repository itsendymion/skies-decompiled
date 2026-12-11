typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattlePieceTaskIdleState BattlePieceTaskIdleState;
typedef struct BattlePieceTaskIdleObject BattlePieceTaskIdleObject;

typedef struct BattlePieceTaskIdleWorkEntry {
    s8 index;
    char pad_01[3];
    s32 value;
    char pad_08[4];
} BattlePieceTaskIdleWorkEntry;

struct BattlePieceTaskIdleState {
    s16 index;
    char pad_02[0x0E];
    void (*callback_10)(void);
};

struct BattlePieceTaskIdleObject {
    void (*callback)(void);
    char pad_04[0x15];
    s8 slot_state;
    char pad_1A[0x0A];
    BattlePieceTaskIdleState *state;
};

typedef struct BattlePieceTaskIdleSlot {
    char pad_00[0x0D];
    s8 value_0D;
    char pad_0E[2];
} BattlePieceTaskIdleSlot;

extern BattlePieceTaskIdleObject *battle_piece_tasks[];
extern BattlePieceTaskIdleWorkEntry board_step_candidates[12];
extern BattlePieceTaskIdleSlot battle_slots[];

extern void battle_piece_task_wait_then_callback(void);
extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_board_collect_candidates(int index, BattlePieceTaskIdleWorkEntry *entries, int flags);
extern void battle_slot_pick_idle_state(s16 index, int mode);

void battle_piece_task_idle(BattlePieceTaskIdleObject *object)
{
    BattlePieceTaskIdleState *state;
    s16 index;
    int count;
    s32 value;

    state = object->state;
    index = state->index;
    state = battle_piece_tasks[index]->state;
    if (state->callback_10 != 0) {
        battle_piece_tasks[index]->callback = battle_piece_task_wait_then_callback;
        battle_piece_tasks[index]->slot_state = 0;
        if (battle_slot_readiness_filter(index, 0x16) != 0) {
            if (index <= 3) {
                for (count = 0; count < 12; count++) {
                    board_step_candidates[count].value = 127;
                    board_step_candidates[count].index = -1;
                }
                battle_board_collect_candidates(index, board_step_candidates, 2);
                value = board_step_candidates[0].index;
            } else {
                for (count = 0; count < 12; count++) {
                    board_step_candidates[count].value = 127;
                    board_step_candidates[count].index = -1;
                }
                battle_board_collect_candidates(index, board_step_candidates, 1);
                value = board_step_candidates[0].index;
            }
            battle_slots[index].value_0D = value;
            battle_slot_pick_idle_state(index, 2);
        }
    }
}
