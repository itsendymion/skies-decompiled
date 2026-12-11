typedef signed short s16;
typedef signed int s32;

typedef struct BattleRecordTableFindNamedPayloadSlot {
    s32 count;
    void *payload;
    char name[0x14];
} BattleRecordTableFindNamedPayloadSlot;

extern BattleRecordTableFindNamedPayloadSlot *battle_resource_registry;

extern s32 fn_8025EF88(char *left, char *right);

void *battle_record_table_find_named_payload(char *name) {
    s32 offset = 0;
    s16 index = 0;
    s32 count;

    while ((count = *(s32 *)((char *)battle_resource_registry + offset)) > 0) {
        BattleRecordTableFindNamedPayloadSlot *slot = (BattleRecordTableFindNamedPayloadSlot *)((char *)battle_resource_registry + offset);

        if (count == 9999999 && fn_8025EF88(name, slot->name) == 0) {
            return battle_resource_registry[index].payload;
        }
        offset += sizeof(BattleRecordTableFindNamedPayloadSlot);
        index++;
    }

    return 0;
}
