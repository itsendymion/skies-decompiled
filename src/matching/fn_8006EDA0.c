typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleSelectorNextUsableRecord {
    char pad_00[0x1C];
    u32 flags_1C;
} BattleSelectorNextUsableRecord;

typedef struct BattleSelectorNextUsableEntry {
    s32 state_00;
    char pad_04[0x1C];
} BattleSelectorNextUsableEntry;

extern s8 battle_turn_order[];
extern BattleSelectorNextUsableRecord *battle_members[];
extern BattleSelectorNextUsableEntry battle_command_records[];
extern s8 battle_turn_index;

extern s32 battle_slot_is_able(s8 index);

s32 battle_selector_next_usable(void) {
    s8 *table;
    s32 candidate;
    s32 index;
    BattleSelectorNextUsableRecord **records;
    BattleSelectorNextUsableEntry *entries;

    table = battle_turn_order;
    records = battle_members;
    entries = battle_command_records;
    index = battle_turn_index;
    table += index;

    for (;;) {
        index++;
        table++;
        if (index >= 12) {
            return -1;
        }

        candidate = *table;
        if (candidate == -1) {
            return -1;
        }
        if (battle_slot_is_able(candidate) == 0) {
            continue;
        }
        if ((records[candidate]->flags_1C & 0x6500) != 0) {
            continue;
        }
        if (entries[candidate].state_00 == 11) {
            continue;
        }
        return candidate;
    }
}
