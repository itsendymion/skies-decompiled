typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleActorFindRecordEntry {
    s16 id_00;
    s16 kind_02;
    u8 pad_04[0x08];
    s16 sub_0C;
    u8 pad_0E[0x0A];
} BattleActorFindRecordEntry;

typedef struct BattleActorFindRecordTable {
    u8 pad_00[0xDC];
    BattleActorFindRecordEntry *entries_DC;
} BattleActorFindRecordTable;

typedef struct BattleActorFindRecordObject {
    u8 pad_00[0x4C];
    BattleActorFindRecordTable *table_4C;
} BattleActorFindRecordObject;


s32 battle_actor_find_record(BattleActorFindRecordObject *object, s16 id, s16 sub)
{
    s32 offset;
    BattleActorFindRecordEntry *entry;
    u8 *base;
    s32 i;

    i = 0;
    base = (u8 *)object->table_4C->entries_DC;
    offset = 0;
    entry = (BattleActorFindRecordEntry *)base;
    while (entry->kind_02 != 3) {
        BattleActorFindRecordEntry *row = (BattleActorFindRecordEntry *)(base + offset);
        if (id == row->id_00) {
            if (sub >= 0) {
                if (sub == row->sub_0C) {
                    return i;
                }
            } else {
                return i;
            }
        }
        offset += 0x18;
        entry++;
        i++;
    }
    return -1;
}
