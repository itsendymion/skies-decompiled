typedef signed char s8;

typedef struct Fn8008E2B0State {
    char pad_00[0x10];
    void (*callback_10)(void);
} Fn8008E2B0State;

typedef struct Fn8008E2B0Object {
    char pad_00[0x24];
    Fn8008E2B0State *state_24;
} Fn8008E2B0Object;

extern Fn8008E2B0Object *battle_piece_tasks[];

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
