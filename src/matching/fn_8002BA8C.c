typedef unsigned char u8;
typedef signed short s16;

typedef struct {
    char pad0[0x72];
    s16 chance;
    s16 value0;
    s16 value1;
} Fn8002BA8CEntry;

typedef struct {
    char pad0[0x110];
    Fn8002BA8CEntry *entries;
} Fn8002BA8CRecord;

typedef int (*Fn8002BA8CHandler)(void);

extern Fn8002BA8CRecord *battle_members[];
extern s16 *party_spirit;
extern Fn8002BA8CHandler battle_drop_chance_predicates[];
extern int game_rand(void);

void battle_enemy_roll_drop_row(s16 index) {
    Fn8002BA8CRecord *record;
    Fn8002BA8CEntry *entries;
    Fn8002BA8CEntry *entry;
    int i;

    record = battle_members[index];
    entries = record->entries;
    entry = entries;
    i = 0;
    do {
        u8 chance = (u8)entry->chance;

        if (chance != 0xff) {
            if (chance <= 100) {
                if (game_rand() % 100 < chance) {
                    party_spirit[index * 2 - 1] =
                        ((Fn8002BA8CEntry *)((char *)entries + i * 6))->value0;
                    party_spirit[index * 2] =
                        ((Fn8002BA8CEntry *)((char *)entries + i * 6))->value1;
                    return;
                }
            } else if (battle_drop_chance_predicates[chance - 101]()) {
                party_spirit[index * 2 - 1] =
                    ((Fn8002BA8CEntry *)((char *)entries + i * 6))->value0;
                party_spirit[index * 2] =
                    ((Fn8002BA8CEntry *)((char *)entries + i * 6))->value1;
                return;
            }
        }

        i++;
        entry = (Fn8002BA8CEntry *)((char *)entry + 6);
    } while (i < 4);
}
