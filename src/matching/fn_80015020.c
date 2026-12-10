typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef union Fn80015020Index {
    u8 raw;
    s8 signed_value;
} Fn80015020Index;

typedef struct Fn80015020Record {
    u8 pad_00[0x1C];
    u32 flags_1C;
} Fn80015020Record;

typedef struct Fn80015020Object {
    Fn80015020Index index_00;
    u8 pad_01[0x43];
    u32 flags_44;
} Fn80015020Object;

typedef struct Fn80015020Child {
    u8 pad_00[0x4C];
    Fn80015020Object *object_4C;
} Fn80015020Child;

typedef struct Fn80015020Root {
    u8 pad_00[0x24];
    Fn80015020Child *child_24;
} Fn80015020Root;

extern Fn80015020Record *battle_members[];
extern Fn80015020Root *battle_character_find_by_id(s32 index);
extern void battle_status_window_clear_or_latch_mask(s16 index, u16 mask, s32 mode);

void battle_slot_dispatch_missing_capabilities(s32 index)
{
    Fn80015020Root *root;
    Fn80015020Child *child;
    Fn80015020Object *object;
    u32 flags;
    u16 mask = 0;

    root = battle_character_find_by_id(index);
    if (root == 0) {
        return;
    }

    child = root->child_24;
    object = child->object_4C;
    flags = object->flags_44;
    flags &= ~battle_members[object->index_00.signed_value]->flags_1C;
    if (flags & 0x00000080) {
        mask |= 0x0001;
    }
    if (flags & 0x00000200) {
        mask |= 0x0020;
    }
    if (flags & 0x00000400) {
        mask |= 0x0008;
    }
    if (flags & 0x00000800) {
        mask |= 0x0010;
    }
    if (flags & 0x00004000) {
        mask |= 0x0004;
    }
    if (flags & 0x00001000) {
        mask |= 0x0040;
    }
    if (flags & 0x00080000) {
        mask |= 0x0080;
    }
    if (flags & 0x00040000) {
        mask |= 0x0100;
    }
    if (flags & 0x00100000) {
        mask |= 0x0200;
    }
    if (flags & 0x00200000) {
        mask |= 0x0400;
    }

    if (mask != 0) {
        battle_status_window_clear_or_latch_mask(object->index_00.signed_value, mask, 0);
    }
}
