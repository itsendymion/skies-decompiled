typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80161F04Owner {
    u8 pad_00[0xB4];
    f32 value_b4;
    f32 value_b8;
    f32 value_bc;
    void *value_c0;
    void *value_c4;
    void *value_c8;
    u8 pad_cc[0xA0];
    u16 flag_16c;
} Fn80161F04Owner;

typedef struct Fn80161F04Child {
    u8 pad_00[8];
    Fn80161F04Owner *owner_08;
    u8 pad_0c[0x16C];
    s32 state_178;
    u32 value_17c;
} Fn80161F04Child;

typedef struct Fn80161F04Root {
    u8 pad_00[0x1D8];
    Fn80161F04Child *child_1d8;
} Fn80161F04Root;

typedef struct Fn80161F04Event {
    u8 pad_00[0x18];
    u16 value_18;
} Fn80161F04Event;

extern const f32 lbl_8034AA80;
extern void attached_actor_pose(Fn80161F04Root *root);

s32 script_cmd_pose_link_end(Fn80161F04Root *root, Fn80161F04Event *event) {
    Fn80161F04Child *child = root->child_1d8;
    Fn80161F04Owner *owner = child->owner_08;
    u32 valid;

    if (child == 0) {
        valid = 0;
    } else {
        s32 state = child->state_178;
        valid = 0;
        if (state == 1 || state == 3) {
            valid = 1;
        }
        valid = (-valid | valid) >> 31;
    }
    if ((s32)valid == 0) {
        return 0;
    }

    if (child->value_17c == event->value_18) {
        if (child->state_178 != 3) {
            return 0;
        }
        child->state_178 = 2;
        attached_actor_pose(root);
        child->state_178 = 0;
        owner->flag_16c = 0;
        {
            f32 zero = lbl_8034AA80;
            owner->value_b4 = zero;
            owner->value_b8 = zero;
            owner->value_bc = zero;
        }
        owner->value_c0 = 0;
        owner->value_c4 = 0;
        owner->value_c8 = 0;
    }
    return 0;
}
