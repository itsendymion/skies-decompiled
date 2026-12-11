typedef signed char s8;

typedef struct BattlePiecesIdleAllExceptState {
    char pad_00[0x10];
    void (*callback_10)(void);
} BattlePiecesIdleAllExceptState;

typedef struct BattlePiecesIdleAllExceptObject {
    char pad_00[0x24];
    BattlePiecesIdleAllExceptState *state_24;
} BattlePiecesIdleAllExceptObject;

extern BattlePiecesIdleAllExceptObject *battle_piece_tasks[];

extern int battle_slot_is_able(s8 index);
extern void battle_piece_task_idle(void);

void battle_pieces_idle_all_except(int excluded) {
    int index;

    for (index = 0; index < 12; index++) {
        if (index != excluded && battle_slot_is_able((s8)index) != 0) {
            battle_piece_tasks[index]->state_24->callback_10 = battle_piece_task_idle;
        }
    }
}
