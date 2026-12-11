typedef unsigned int u32;

typedef struct BattleAiPendingBit9Record {
    char pad[0x10];
    u32 flags;
} BattleAiPendingBit9Record;

extern BattleAiPendingBit9Record* battle_members[];

int battle_ai_pending_bit9(int index) {
    return (battle_members[index]->flags >> 9) & 1;
}
