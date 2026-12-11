typedef struct ActorScriptTargetChild {
    char pad_0[8];
    void *value;
} ActorScriptTargetChild;

typedef struct ActorScriptTargetRoot {
    char pad_0[0x1d8];
    ActorScriptTargetChild *child;
} ActorScriptTargetRoot;

/*
 * Returns the actor's script target (+0x1D8 -> +0x08), or the actor itself.
 */
void *actor_script_target(ActorScriptTargetRoot *root) {
    ActorScriptTargetChild *child = root->child;

    if (child == 0) {
        return root;
    }

    if (child->value == 0) {
        return root;
    }

    return child->value;
}
