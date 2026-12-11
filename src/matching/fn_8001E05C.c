typedef signed char s8;

typedef struct BattleCharacterResolvePartnerEntryState {
    s8 index_00;
} BattleCharacterResolvePartnerEntryState;

typedef struct BattleCharacterResolvePartnerEntryInner {
    char pad_00[0x4C];
    BattleCharacterResolvePartnerEntryState *state_4C;
} BattleCharacterResolvePartnerEntryInner;

typedef struct BattleCharacterResolvePartnerEntry {
    char pad_00[0x24];
    BattleCharacterResolvePartnerEntryInner *inner_24;
} BattleCharacterResolvePartnerEntry;

typedef struct BattleCharacterResolvePartnerSourceState {
    char pad_00[4];
    s8 index_04;
} BattleCharacterResolvePartnerSourceState;

typedef struct BattleCharacterResolvePartnerSourceInner {
    char pad_00[0x4C];
    BattleCharacterResolvePartnerSourceState *state_4C;
} BattleCharacterResolvePartnerSourceInner;

typedef struct BattleCharacterResolvePartnerSource {
    char pad_00[0x24];
    BattleCharacterResolvePartnerSourceInner *inner_24;
} BattleCharacterResolvePartnerSource;

extern BattleCharacterResolvePartnerEntry *battle_character_tasks[];

static inline BattleCharacterResolvePartnerEntry *find_entry(s8 value)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        BattleCharacterResolvePartnerEntry *entry = battle_character_tasks[index];

        if (entry != 0 &&
            entry->inner_24->state_4C->index_00 == value) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

void *battle_character_resolve_partner(BattleCharacterResolvePartnerSource *source)
{
    BattleCharacterResolvePartnerEntry *entry;
    s8 index = source->inner_24->state_4C->index_04;

    entry = find_entry(index);
    entry = entry != 0 ? entry : find_entry(0);
    return entry;
}
