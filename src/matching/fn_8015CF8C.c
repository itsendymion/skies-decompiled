typedef unsigned int u32;
typedef unsigned short u16;

typedef struct OwnerWithTarget {
    char pad00[0x1D8];
    void *target;
} OwnerWithTarget;

typedef struct SourceValue {
    char pad00[0x1C];
    u32 value;
} SourceValue;

/*
 * Script command 0x2A (actor_message_table): stores the argument's low halfword in
 * the script state's +0x18. Finishes at once.
 */
int script_cmd_set_state_word18(OwnerWithTarget *owner, SourceValue *source) {
    /* owner->target is the script state (+0x1D8), not the state's target. */
    *(u16 *)((char *)owner->target + 0x18) = source->value;
    return 0;
}
