typedef struct Fn8015F180Child {
    char pad_0[8];
    void *value;
} Fn8015F180Child;

typedef struct Fn8015F180Root {
    char pad_0[0x1d8];
    Fn8015F180Child *child;
} Fn8015F180Root;

/*
 * Returns the actor's script target (+0x1D8 -> +0x08), or the actor itself.
 */
void *actor_script_target(Fn8015F180Root *root) {
    Fn8015F180Child *child = root->child;

    if (child == 0) {
        return root;
    }

    if (child->value == 0) {
        return root;
    }

    return child->value;
}
