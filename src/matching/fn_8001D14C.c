typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleCharacterFinishHistoryEntryEntry {
    s8 index;
    unsigned char pad_001[0x1F];
    s16 value;
    unsigned char pad_022[0xCA];
    u32 flags;
    unsigned char pad_0F0[0x44];
    u32 state;
    unsigned char pad_138[0xA4];
    void *handle;
} BattleCharacterFinishHistoryEntryEntry;

typedef struct BattleCharacterFinishHistoryEntryGlobalEntry {
    unsigned char pad_00[9];
    unsigned char active;
    unsigned char pad_0A[6];
} BattleCharacterFinishHistoryEntryGlobalEntry;

extern BattleCharacterFinishHistoryEntryGlobalEntry battle_slots[];
extern void battle_character_history_push(BattleCharacterFinishHistoryEntryEntry *entry, s8 value);

void battle_character_finish_history_entry(BattleCharacterFinishHistoryEntryEntry *entry)
{
    if ((entry->flags & 0x10) != 0) {
        if (entry->handle != 0) {
            battle_character_history_push(entry, (s8)entry->value);
            battle_slots[entry->index].active = 1;
        }
        entry->flags &= 0xFFFFFFEFu;
        entry->state = 1;
    }
    entry->flags &= 0xFFFBFFFFu;
}
