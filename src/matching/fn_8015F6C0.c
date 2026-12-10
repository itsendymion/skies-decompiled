typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct Fn8015F6C0FloatVec {
    f32 x;
    f32 y;
    f32 z;
} Fn8015F6C0FloatVec;

typedef struct Fn8015F6C0IntVec {
    s32 x;
    s32 y;
    s32 z;
} Fn8015F6C0IntVec;

typedef struct Fn8015F6C0Child {
    char pad_000[0x178];
    s32 state_178;
    u32 value_17C;
    s32 value_180;
    Fn8015F6C0FloatVec float_vec_184;
    Fn8015F6C0IntVec int_vec_190;
} Fn8015F6C0Child;

typedef struct Fn8015F6C0Root {
    char pad_000[0x16C];
    u16 flag_16C;
    char pad_16E[0x6A];
    Fn8015F6C0Child *child_1D8;
} Fn8015F6C0Root;

extern f32 lbl_8034AA80;
extern void attached_actor_pose(Fn8015F6C0Root *root);

/*
 * Starts the actor's pose link: state 1, linked resource id +0x17C, mode
 * +0x180, offset position +0x184 and integer rotation +0x190 (null vectors
 * give zeros), then runs one pose update through attached_actor_pose.
 */
void pose_link_start(Fn8015F6C0Root *root, u32 value_17C, s32 value_180,
                 Fn8015F6C0FloatVec *float_vec,
                 Fn8015F6C0IntVec *int_vec) {
    Fn8015F6C0Child *child = root->child_1D8;

    if (child != 0) {
        child->state_178 = 1;
        root->flag_16C = 1;
        child->value_17C = value_17C;
        child->value_180 = value_180;

        if (float_vec != 0) {
            child->float_vec_184.x = float_vec->x;
            child->float_vec_184.y = float_vec->y;
            child->float_vec_184.z = float_vec->z;
        } else {
            f32 zero = lbl_8034AA80;
            child->float_vec_184.z = zero;
            child->float_vec_184.y = zero;
            child->float_vec_184.x = zero;
        }

        if (int_vec != 0) {
            child->int_vec_190.x = int_vec->x;
            child->int_vec_190.y = int_vec->y;
            child->int_vec_190.z = int_vec->z;
        } else {
            child->int_vec_190.z = 0;
            child->int_vec_190.y = 0;
            child->int_vec_190.x = 0;
        }

        attached_actor_pose(root);
    }
}
