typedef unsigned int u32;

typedef struct BattleAiPendingBit11Record {
    char pad[0x10];
    u32 flags;
} BattleAiPendingBit11Record;

extern BattleAiPendingBit11Record* battle_members[];

int battle_ai_pending_bit11(int index) {
    return (battle_members[index]->flags >> 11) & 1;
}
