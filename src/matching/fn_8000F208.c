typedef unsigned char u8;

typedef struct MatchData {
    char pad_00[0xC];
} MatchData;

typedef struct EntryMiddle {
    char pad_00[0x10];
    MatchData *match_data;
} EntryMiddle;

typedef struct Entry {
    char pad_00[0x24];
    EntryMiddle *middle;
} Entry;

extern Entry *battle_character_tasks[];
extern int name_is_ma1_or_ma2(void *data);

int battle_ma_model_find_first(Entry **out) {
    Entry *entry;
    u8 index;

    for (index = 0; index < 14; index++) {
        entry = battle_character_tasks[index];
        if (entry != 0 && name_is_ma1_or_ma2(entry->middle->match_data + 1) != 0) {
            *out = entry;
            return 1;
        }
    }
    return 0;
}
