typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleAiVyseLevelLeadsBy4Global {
    u8 pad0[0xB];
    s8 value;
} BattleAiVyseLevelLeadsBy4Global;

typedef struct BattleAiVyseLevelLeadsBy4Record {
    u8 pad0[0x80];
    s16 value;
} BattleAiVyseLevelLeadsBy4Record;

extern BattleAiVyseLevelLeadsBy4Global game_progress;

int battle_ai_vyse_level_leads_by_4(int unused, BattleAiVyseLevelLeadsBy4Record *record) {
    s16 recordValue = record->value;
    s8 globalValue = game_progress.value;

    (void)unused;
    if (globalValue - recordValue >= 4) {
        return 1;
    }
    return 0;
}
