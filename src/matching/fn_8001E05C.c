typedef signed char s8;

typedef struct Fn8001E05CEntryState {
    s8 index_00;
} Fn8001E05CEntryState;

typedef struct Fn8001E05CEntryInner {
    char pad_00[0x4C];
    Fn8001E05CEntryState *state_4C;
} Fn8001E05CEntryInner;

typedef struct Fn8001E05CEntry {
    char pad_00[0x24];
    Fn8001E05CEntryInner *inner_24;
} Fn8001E05CEntry;

typedef struct Fn8001E05CSourceState {
    char pad_00[4];
    s8 index_04;
} Fn8001E05CSourceState;

typedef struct Fn8001E05CSourceInner {
    char pad_00[0x4C];
    Fn8001E05CSourceState *state_4C;
} Fn8001E05CSourceInner;

typedef struct Fn8001E05CSource {
    char pad_00[0x24];
    Fn8001E05CSourceInner *inner_24;
} Fn8001E05CSource;

extern Fn8001E05CEntry *battle_character_tasks[];

static inline Fn8001E05CEntry *find_entry(s8 value)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        Fn8001E05CEntry *entry = battle_character_tasks[index];

        if (entry != 0 &&
            entry->inner_24->state_4C->index_00 == value) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

void *battle_character_resolve_partner(Fn8001E05CSource *source)
{
    Fn8001E05CEntry *entry;
    s8 index = source->inner_24->state_4C->index_04;

    entry = find_entry(index);
    entry = entry != 0 ? entry : find_entry(0);
    return entry;
}
