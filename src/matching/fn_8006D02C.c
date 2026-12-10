typedef short s16;
typedef int s32;

typedef struct Fn8006D02CState {
    char pad_0[4];
    s16 counter;
} Fn8006D02CState;

extern void battle_resource_node_destroy(Fn8006D02CState *state, s32 arg1);

/* Drops one reference (+0x04) from a resource node; at zero, destroys it
   with battle_resource_node_destroy. Returns the remaining count, or 0. */
s32 battle_resource_node_drop_reference(Fn8006D02CState *state, s32 arg1) {
    s32 counter = state->counter;

    if (counter == 0) {
        return 0;
    }

    state->counter = counter - 1;
    {
        s16 remaining = state->counter;

        if (remaining == 0) {
            battle_resource_node_destroy(state, arg1);
            return 0;
        }

        return remaining;
    }
}
