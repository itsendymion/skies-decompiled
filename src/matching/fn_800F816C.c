typedef unsigned char u8;

typedef struct NpcWalkerScriptHandlerState {
    char pad_00[0x19];
    u8 value_19;
    char pad_1A[0x0A];
    void *inner_24;
} NpcWalkerScriptHandlerState;

extern int npc_walker_state_from_mode(void *inner);

int npc_walker_script_handler(NpcWalkerScriptHandlerState *state) {
    int value = 10;

    if (state != 0) {
        if (state->inner_24 != 0) {
            value = npc_walker_state_from_mode(state->inner_24);
        }
        state->value_19 = value;
    }
    return 1;
}
