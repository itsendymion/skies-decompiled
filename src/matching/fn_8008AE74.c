typedef unsigned int u32;

typedef struct BattleAiPendingBit12Record {
    char pad[0x10];
    u32 flags;
} BattleAiPendingBit12Record;

extern BattleAiPendingBit12Record* battle_members[];

int battle_ai_pending_bit12(int index) {
    return (battle_members[index]->flags >> 12) & 1;
}
