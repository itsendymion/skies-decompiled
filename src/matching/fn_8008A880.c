typedef unsigned int u32;

typedef struct BattleAiTakePending20000Record {
    char pad[0x10];
    u32 flags;
} BattleAiTakePending20000Record;

extern BattleAiTakePending20000Record* battle_members[];

int battle_ai_take_pending_20000(int index) {
    BattleAiTakePending20000Record* record = battle_members[index];
    u32 flags = record->flags;

    if (flags & 0x20000) {
        record->flags = flags & ~0x20000u;
        return 1;
    }

    return 0;
}
