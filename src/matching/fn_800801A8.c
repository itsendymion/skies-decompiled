typedef signed short s16;
typedef unsigned char u8;

typedef struct BattlePieceTaskWaitThenCallbackState BattlePieceTaskWaitThenCallbackState;
typedef struct BattlePieceTaskWaitThenCallbackObject BattlePieceTaskWaitThenCallbackObject;

struct BattlePieceTaskWaitThenCallbackState {
    s16 index;
    char pad_02[0x0E];
    void (*callback_10)(BattlePieceTaskWaitThenCallbackObject *);
};

struct BattlePieceTaskWaitThenCallbackObject {
    void (*callback)(BattlePieceTaskWaitThenCallbackObject *);
    char pad_04[0x15];
    u8 state;
    char pad_1A[0x0A];
    BattlePieceTaskWaitThenCallbackState *state_24;
};

extern BattlePieceTaskWaitThenCallbackObject *battle_piece_tasks[];

extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);

void battle_piece_task_wait_then_callback(BattlePieceTaskWaitThenCallbackObject *object) {
    s16 index;

    index = object->state_24->index;
    switch (object->state) {
    case 0:
        if (battle_slot_readiness_filter(index, 0x16) != 0) {
            battle_slot_pick_idle_state(index, 0);
            object->state = 1;
        }
        break;

    case 1:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            if (battle_piece_tasks[index]->state_24->callback_10 != 0) {
                battle_piece_tasks[index]->callback =
                    battle_piece_tasks[index]->state_24->callback_10;
                battle_piece_tasks[index]->state = 0;
                battle_piece_tasks[index]->state_24->callback_10 = 0;
            }
        }
        break;
    }
}
