typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleAiVyseLevelLeadsBy8Global {
    u8 pad0[0xb];
    s8 value;
} BattleAiVyseLevelLeadsBy8Global;

typedef struct BattleAiVyseLevelLeadsBy8Record {
    u8 pad0[0x80];
    s16 value;
} BattleAiVyseLevelLeadsBy8Record;

extern BattleAiVyseLevelLeadsBy8Global game_progress;

int battle_ai_vyse_level_leads_by_8(int unused, BattleAiVyseLevelLeadsBy8Record* record) {
    s16 recordValue = record->value;
    s8 globalValue = game_progress.value;

    (void)unused;
    if (globalValue - recordValue >= 8) {
        return 1;
    }
    return 0;
}
