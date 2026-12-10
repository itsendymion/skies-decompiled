typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct Fn80014BA8Record {
    u8 pad_00[0x1C];
    u32 flags_1C;
} Fn80014BA8Record;

typedef struct Fn80014BA8Object {
    s8 index_00;
} Fn80014BA8Object;

typedef struct Fn80014BA8Child {
    u8 pad_00[0x4C];
    Fn80014BA8Object *object_4C;
} Fn80014BA8Child;

typedef struct Fn80014BA8Root {
    u8 pad_00[0x24];
    Fn80014BA8Child *child_24;
} Fn80014BA8Root;

extern Fn80014BA8Record *battle_members[];
extern Fn80014BA8Root *battle_character_find_by_id(s8 index);
extern void battle_status_window_clear_or_latch_mask(s16 index, u16 mask, s32 mode);

void battle_objects_dispatch_missing_capabilities(void)
{
    s8 index;

    for (index = 0; index < 12; index++) {
        Fn80014BA8Root *root = battle_character_find_by_id(index);

        if (root != 0) {
            s8 object_index = root->child_24->object_4C->index_00;
            u32 flags = battle_members[object_index]->flags_1C;
            u16 mask = 0;

            if (!(flags & 0x00000080)) {
                mask |= 0x0001;
            }
            if (!(flags & 0x00000200)) {
                mask |= 0x0020;
            }
            if (!(flags & 0x00000400)) {
                mask |= 0x0008;
            }
            if (!(flags & 0x00000800)) {
                mask |= 0x0010;
            }
            if (!(flags & 0x00004000)) {
                mask |= 0x0004;
            }
            if (!(flags & 0x00040000)) {
                mask |= 0x0100;
            }

            if (mask != 0) {
                battle_status_window_clear_or_latch_mask(object_index, mask, 0);
            }
        }
    }
}
