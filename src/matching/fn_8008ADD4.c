typedef unsigned int u32;

typedef struct BattleAiTakePending100Cond51Record {
    char pad[0x10];
    u32 flags;
} BattleAiTakePending100Cond51Record;

extern BattleAiTakePending100Cond51Record* battle_members[];

/* AI condition (ai_tests[51]): test-and-clear pending bit 0x100
 * in the acting slot's +0x10 word; returns 1 if it was set.
 */
int battle_ai_take_pending_100_cond51(int index) {
    BattleAiTakePending100Cond51Record* record = battle_members[index];
    u32 flags = record->flags;

    if (flags & 0x100) {
        record->flags = flags & ~0x100u;
        return 1;
    }

    return 0;
}

/* Already-noted getters: bits 15 and 14 of the +0x10 word. */
int battle_ai_pending_bit15(int index) {
    return (battle_members[index]->flags >> 15) & 1;
}

int battle_ai_pending_bit14(int index) {
    return (battle_members[index]->flags >> 14) & 1;
}
