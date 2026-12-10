typedef signed short s16;
typedef unsigned int u32;

typedef struct State {
    char pad0[0x6];
    s16 field6;
    s16 field8;
    char padA[0xA];
    s16 field14;
    s16 field16;
    char pad18[0xD4];
    u32 flags;
} State;

/* Commits the pending pair +0x14/+0x16 into +0x06/+0x08 when flag 0x8000 of
   +0xEC is set, clearing the flag. */
void battle_actor_commit_pending_mode(State *state) {
    u32 flags = state->flags;

    if (flags & 0x00008000u) {
        state->flags = flags & ~0x00008000u;
        state->field6 = state->field14;
        state->field8 = state->field16;
    }
}
