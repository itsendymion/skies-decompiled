typedef unsigned int u32;

typedef struct ActorHasScriptTargetChild {
    char pad_00[0x8];
    u32 value_08;
} ActorHasScriptTargetChild;

typedef struct ActorHasScriptTargetRoot {
    char pad_000[0x1D8];
    ActorHasScriptTargetChild* child_1D8;
} ActorHasScriptTargetRoot;

/*
 * Returns 1 when the actor has a script state with a target, else 0.
 */
u32 actor_has_script_target(ActorHasScriptTargetRoot* root) {
    ActorHasScriptTargetChild* child = root->child_1D8;

    if (child != 0) {
        u32 value = child->value_08;
        return (-value | value) >> 31;
    }

    return 0;
}
