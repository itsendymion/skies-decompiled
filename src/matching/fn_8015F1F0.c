typedef unsigned int u32;

typedef struct Fn8015F1F0Child {
    char pad_00[0x8];
    u32 value_08;
} Fn8015F1F0Child;

typedef struct Fn8015F1F0Root {
    char pad_000[0x1D8];
    Fn8015F1F0Child* child_1D8;
} Fn8015F1F0Root;

/*
 * Returns 1 when the actor has a script state with a target, else 0.
 */
u32 actor_has_script_target(Fn8015F1F0Root* root) {
    Fn8015F1F0Child* child = root->child_1D8;

    if (child != 0) {
        u32 value = child->value_08;
        return (-value | value) >> 31;
    }

    return 0;
}
