typedef unsigned int u32;

typedef struct BattleAiTakePending2000Record {
    char pad[0x10];
    u32 flags;
} BattleAiTakePending2000Record;

extern BattleAiTakePending2000Record* battle_members[];

/* AI condition (ai_tests[53]): test-and-clear pending bit 0x2000
 * in the acting slot's +0x10 word; returns 1 if it was set.
 */
int battle_ai_take_pending_2000(int index) {
    BattleAiTakePending2000Record* record = battle_members[index];
    u32 flags = record->flags;

    if (flags & 0x2000) {
        record->flags = flags & ~0x2000u;
        return 1;
    }

    return 0;
}
