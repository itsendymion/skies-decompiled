typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleObjectSetModeFromRecordEntry {
    char pad0[2];
    s16 type;
    char pad4[4];
    u32 flags;
    char padC[0xC];
} BattleObjectSetModeFromRecordEntry;

typedef struct BattleObjectSetModeFromRecordLevel3 {
    char pad0[0xC];
    BattleObjectSetModeFromRecordEntry *entries;
} BattleObjectSetModeFromRecordLevel3;

typedef struct BattleObjectSetModeFromRecordLevel2 {
    char pad0[0x30];
    BattleObjectSetModeFromRecordLevel3 *level3;
} BattleObjectSetModeFromRecordLevel2;

typedef struct BattleObjectSetModeFromRecordLevel1 {
    char pad0[0x10];
    BattleObjectSetModeFromRecordLevel2 *level2;
    char pad14[0x30];
    unsigned char state44;
} BattleObjectSetModeFromRecordLevel1;

typedef struct BattleObjectSetModeFromRecordOuter {
    char pad0[0x24];
    BattleObjectSetModeFromRecordLevel1 *level1;
} BattleObjectSetModeFromRecordOuter;

static inline s16 find_index_8001C410(BattleObjectSetModeFromRecordEntry *entry) {
    s16 index = 0;

    for (;;) {
        s16 type = entry->type;

        if (type == 3) {
            break;
        }

        if (type == 0) {
            return index;
        }

        entry++;
        index++;
    }

    return -1;
}

void battle_object_set_mode_from_record(BattleObjectSetModeFromRecordOuter *obj) {
    BattleObjectSetModeFromRecordLevel1 *level1 = obj->level1;
    BattleObjectSetModeFromRecordLevel2 *level2 = level1->level2;
    BattleObjectSetModeFromRecordLevel3 *level3 = level2->level3;
    BattleObjectSetModeFromRecordEntry *first = level3->entries;
    s16 index = find_index_8001C410(first);
    u32 flags = first[index].flags;

    if ((flags & 0x40000) != 0) {
        level1->state44 = 4;
    }
}
