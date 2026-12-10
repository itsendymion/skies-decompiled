typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct Fn80015138Record {
    u8 pad_00[0x1C];
    u32 flags_1C;
} Fn80015138Record;

typedef struct Fn80015138Object {
    s8 index_00;
    u8 pad_01[0x43];
    u32 flags_44;
} Fn80015138Object;

typedef struct Fn80015138Child {
    u8 pad_00[0x4C];
    Fn80015138Object *object_4C;
} Fn80015138Child;

typedef struct Fn80015138Root {
    u8 pad_00[0x24];
    Fn80015138Child *child_24;
} Fn80015138Root;

extern Fn80015138Record *battle_members[];
extern Fn80015138Root *battle_character_find_by_id(int index);
extern void battle_status_window_show_or_hide_gated(u8 index, s32 state);
extern void battle_status_window_set_step_gated(u8 index, s32 state);
extern void battle_status_window_clear_or_latch_mask(s16 index, u16 mask, s32 mode);

void battle_slot_group_reconcile_capabilities(u8 group)
{
    int start;
    Fn80015138Object *object;
    u16 mask;
    s8 end;
    u32 record_flags;
    int start_temp;
    int end_temp;

    if (group != 0) {
        start_temp = 4;
        end_temp = 12;
    } else {
        start_temp = 0;
        end_temp = 4;
    }

    start = start_temp;
    end = end_temp;

    while ((s8)start < end) {
        Fn80015138Root *root = battle_character_find_by_id(start);

        if (root != 0) {
            object = root->child_24->object_4C;
            record_flags = battle_members[object->index_00]->flags_1C;
            mask = 0;

            object->flags_44 &= 0x00044E80;
            object->flags_44 &= ~(record_flags & 0x00044E80);

            if (object->flags_44 & 0x00000080) {
                mask |= 0x0001;
            }
            if (object->flags_44 & 0x00000200) {
                mask |= 0x0020;
            }
            if (object->flags_44 & 0x00000400) {
                mask |= 0x0008;
            }
            if (object->flags_44 & 0x00000800) {
                mask |= 0x0010;
            }
            if (object->flags_44 & 0x00004000) {
                mask |= 0x0004;
            }
            if (object->flags_44 & 0x00040000) {
                mask |= 0x0100;
            }

            if (mask != 0) {
                battle_status_window_show_or_hide_gated(object->index_00, 1);
                battle_status_window_set_step_gated(object->index_00, 8);
                battle_status_window_clear_or_latch_mask(object->index_00, mask, 1);
            }
        }

        start++;
    }
}
