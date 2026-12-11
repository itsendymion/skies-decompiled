typedef unsigned int u32;

typedef struct BattleAiTakePending100Record {
    char pad[0x10];
    u32 flags;
} BattleAiTakePending100Record;

extern BattleAiTakePending100Record *battle_members[];

int battle_ai_take_pending_100(int index) {
    BattleAiTakePending100Record *record = battle_members[index];
    u32 flags = record->flags;

    if (flags & 0x100) {
        record->flags = flags & ~0x100u;
        return 1;
    }

    return 0;
}
