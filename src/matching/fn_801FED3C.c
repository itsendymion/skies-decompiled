typedef int s32;
typedef unsigned int u32;

typedef struct ScriptCmdEaYieldState {
    char pad_0[0x1c];
    s32 value;
} ScriptCmdEaYieldState;

/*
 * Script command 0xEA (script_opcode_table[0xEA], flags 0): consumes the command word
 * and does nothing else; the chain stops until the next tick.
 */
s32 script_cmd_ea_yield(u32 flags, ScriptCmdEaYieldState *state) {
    if (flags & 1) {
        state->value += 4; /* record cursor at +0x1C */
    }

    return 0;
}
