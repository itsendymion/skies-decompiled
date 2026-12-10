typedef unsigned char u8;

typedef struct Fn8000A38CState {
    u8 pad0[0x19];
    u8 state;
} Fn8000A38CState;

extern Fn8000A38CState* portrait_task;

/* Requests shutdown of the party portrait task (state 3; see
   battle_portrait_task). */
void battle_portrait_request_shutdown(void) {
    Fn8000A38CState* state = portrait_task;

    if (state == 0) {
        return;
    }

    state->state = 3;
}
