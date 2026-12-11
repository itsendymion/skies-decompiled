typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleResourceFreeTableRecord {
    s16 status;
    u8 pad2[0xA];
    void* value;
} BattleResourceFreeTableRecord;

extern void arena_free_list0_clone(void* value);

/* Frees every record's value (+0xC) up to the negative-status
   terminator, then frees the record array. */
void battle_resource_free_table(BattleResourceFreeTableRecord* record) {
    BattleResourceFreeTableRecord* current = record;

    for (;;) {
        if (current->status < 0) {
            break;
        }
        if (current->value != 0) {
            arena_free_list0_clone(current->value);
        }
        current++;
    }

    arena_free_list0_clone(record);
}
