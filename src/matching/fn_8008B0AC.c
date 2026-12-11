typedef signed char s8;
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 battle_round_counter;

typedef struct BattleAiPendingBit7Record {
    char pad[0x10];
    u32 flags;
} BattleAiPendingBit7Record;

extern BattleAiPendingBit7Record* battle_members[];

/* AI condition (ai_tests[37]): the round counter battle_round_counter is at
 * least 5.
 */
u32 battle_ai_round_at_least_5(void) {
    return (s8)battle_round_counter >= 5;
}

/* Already-noted getters: bits 7..2 of the indexed record's +0x10 word. */
u32 battle_ai_pending_bit7(u32 index) {
    return (battle_members[index]->flags >> 7) & 1;
}

u32 battle_ai_pending_bit6(u32 index) {
    return (battle_members[index]->flags >> 6) & 1;
}

u32 battle_ai_pending_bit5(u32 index) {
    return (battle_members[index]->flags >> 5) & 1;
}

u32 battle_ai_pending_bit4(u32 index) {
    return (battle_members[index]->flags >> 4) & 1;
}

u32 battle_ai_pending_bit3(u32 index) {
    return (battle_members[index]->flags >> 3) & 1;
}

u32 battle_ai_pending_bit2(u32 index) {
    return (battle_members[index]->flags >> 2) & 1;
}
