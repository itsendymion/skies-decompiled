typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct BattleObjectsDispatchMissingCapabilitiesRecord {
    u8 pad_00[0x1C];
    u32 flags_1C;
} BattleObjectsDispatchMissingCapabilitiesRecord;

typedef struct BattleObjectsDispatchMissingCapabilitiesObject {
    s8 index_00;
} BattleObjectsDispatchMissingCapabilitiesObject;

typedef struct BattleObjectsDispatchMissingCapabilitiesChild {
    u8 pad_00[0x4C];
    BattleObjectsDispatchMissingCapabilitiesObject *object_4C;
} BattleObjectsDispatchMissingCapabilitiesChild;

typedef struct BattleObjectsDispatchMissingCapabilitiesRoot {
    u8 pad_00[0x24];
    BattleObjectsDispatchMissingCapabilitiesChild *child_24;
} BattleObjectsDispatchMissingCapabilitiesRoot;

extern BattleObjectsDispatchMissingCapabilitiesRecord *battle_members[];
extern BattleObjectsDispatchMissingCapabilitiesRoot *battle_character_find_by_id(s8 index);
extern void battle_status_window_clear_or_latch_mask(s16 index, u16 mask, s32 mode);

void battle_objects_dispatch_missing_capabilities(void)
{
    s8 index;

    for (index = 0; index < 12; index++) {
        BattleObjectsDispatchMissingCapabilitiesRoot *root = battle_character_find_by_id(index);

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
