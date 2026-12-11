typedef unsigned int u32;
typedef int s32;

typedef struct PoseLinkActiveChild {
    char pad_000[0x178];
    s32 state_178;
} PoseLinkActiveChild;

typedef struct PoseLinkActiveRoot {
    char pad_000[0x1D8];
    PoseLinkActiveChild* child_1D8;
} PoseLinkActiveRoot;

/*
 * Returns 1 when the actor's pose link record exists and is active
 * (state 1 or 3), otherwise 0.
 */
u32 pose_link_active(PoseLinkActiveRoot* root) {
    PoseLinkActiveChild* child = root->child_1D8;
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
