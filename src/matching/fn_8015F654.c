typedef int s32;
typedef unsigned short u16;

typedef struct PoseLinkEndChild {
    char pad_000[0x178];
    s32 state_178;
} PoseLinkEndChild;

typedef struct PoseLinkEndRoot {
    char pad_000[0x16C];
    u16 flag_16C;
    char pad_16E[0x6A];
    PoseLinkEndChild* child_1D8;
} PoseLinkEndRoot;

extern void attached_actor_pose(PoseLinkEndRoot* root);

/*
 * Ends the actor's pose link (record at +0x1D8, read by attached_actor_pose): an
 * active link (state 1 or 3) runs one pose update in state 2, then goes to
 * state 0 and clears the root's +0x16C flag.
 */
void pose_link_end(PoseLinkEndRoot* root) {
    PoseLinkEndChild* child = root->child_1D8;

    if (child != 0) {
        s32 state = child->state_178;
        if (state == 1 || state == 3) {
            child->state_178 = 2;
            attached_actor_pose(root);
            child->state_178 = 0;
            root->flag_16C = 0;
        }
    }
}
