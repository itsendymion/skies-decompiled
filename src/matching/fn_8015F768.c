typedef unsigned int u32;
typedef int s32;

typedef struct Fn8015F768Child {
    char pad_000[0x178];
    s32 state_178;
} Fn8015F768Child;

typedef struct Fn8015F768Root {
    char pad_000[0x1D8];
    Fn8015F768Child* child_1D8;
} Fn8015F768Root;

/*
 * Returns 1 when the actor's pose link record exists and is active
 * (state 1 or 3), otherwise 0.
 */
u32 pose_link_active(Fn8015F768Root* root) {
    Fn8015F768Child* child = root->child_1D8;
    s32 value;
    u32 result;

    if (child == 0) {
        return 0;
    }

    value = child->state_178;
    result = 0;
    if (value == 1 || value == 3) {
        result = 1;
    }

    return (-result | result) >> 31;
}
