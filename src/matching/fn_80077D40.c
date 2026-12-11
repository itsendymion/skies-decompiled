typedef signed char s8;
typedef signed short s16;

typedef struct BattleIdTableReleaseEntry {
    s16 id;
    s8 count;
    unsigned char pad_03;
} BattleIdTableReleaseEntry;

typedef struct BattleIdTableReleaseState {
    unsigned char pad_00[0x38];
    BattleIdTableReleaseEntry entries[0x50];
} BattleIdTableReleaseState;

extern BattleIdTableReleaseState *party_spirit;

void battle_id_table_release(s16 id)
{
    BattleIdTableReleaseEntry *cursor;
    BattleIdTableReleaseEntry *base;
    int i;

    base = party_spirit->entries;
    i = 0;
    cursor = base;
    for (;;) {
        if (id == cursor->id) {
            base[i].count--;
            if (base[i].count > 0) {
                return;
            }
            base[i].id = -1;
            return;
        }
        i++;
        cursor++;
        if (i >= 0x50) {
            return;
        }
    }
}
