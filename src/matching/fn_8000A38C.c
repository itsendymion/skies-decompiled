typedef unsigned char u8;

typedef struct BattlePortraitRequestShutdownState {
    u8 pad0[0x19];
    u8 state;
} BattlePortraitRequestShutdownState;

extern BattlePortraitRequestShutdownState* portrait_task;

/* Requests shutdown of the party portrait task (state 3; see
   battle_portrait_task). */
void battle_portrait_request_shutdown(void) {
    BattlePortraitRequestShutdownState* state = portrait_task;

    if (state == 0) {
        return;
    }

    state->state = 3;
}
