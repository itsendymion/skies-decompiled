typedef signed char s8;
typedef signed short s16;

typedef struct BattleIdTableAddEntry {
    s16 id;
    s8 count;
    unsigned char pad_03;
} BattleIdTableAddEntry;

typedef struct BattleIdTableAddState {
    unsigned char pad_00[0x38];
    BattleIdTableAddEntry entries[0x50];
} BattleIdTableAddState;

extern BattleIdTableAddState *party_spirit;

void battle_id_table_add(s16 id)
{
    BattleIdTableAddEntry *cursor;
    BattleIdTableAddEntry *base;
    int i;
    BattleIdTableAddEntry *free_cursor;
    int free_index;

    base = party_spirit->entries;
    i = 0;
    cursor = base;
    for (;;) {
        if (id == cursor->id) {
            if (base[i].count >= 99) {
                return;
            }
            base[i].count++;
            return;
        }
        i++;
        cursor++;
        if (i >= 0x50) {
            break;
        }
    }

    free_index = 0;
    free_cursor = base;
    for (;;) {
        if (free_cursor->id == -1) {
            base[free_index].id = id;
            base[free_index].count = 1;
            return;
        }
        free_index++;
        free_cursor++;
        if (free_index >= 0x50) {
            return;
        }
    }
}
