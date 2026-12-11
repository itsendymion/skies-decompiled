typedef unsigned int u32;

typedef struct ShipScriptCommand27SetFlag10Owner {
    char pad_00[0x1d8];
    u32* state;
} ShipScriptCommand27SetFlag10Owner;

/*
 * Script command 0x27 (actor_message_table): sets state flag 0x10 when the argument
 * is non-zero, else clears it. Flag 0x10 stops script_actor_step from copying the
 * actor's +0x1C into its target. Finishes at once.
 */
int ship_script_command_27_set_flag_10(ShipScriptCommand27SetFlag10Owner* owner, void* event) {
    u32* flags = owner->state;

    if (*(u32*)((char*)event + 0x1c) != 0) {
        flags[0] |= 0x10;
    } else {
        flags[0] &= ~0x10U;
    }

    return 0;
}
