typedef struct {
    char pad_0[0x1c];
    int count;
} ScriptCmdWaitFramesState;

/*
 * Script command 0x1C (actor_message_table): waits; decrements the count and
 * returns 1 (keep running) until it reaches zero.
 */
int script_cmd_wait_frames(void *unused, ScriptCmdWaitFramesState *state) {
    int count = state->count - 1;
    int negated = -count;

    state->count = count;
    return (unsigned int)(negated | count) >> 31;
}
