typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn8008AEDCGlobal {
    u8 pad0[0xB];
    s8 value;
} Fn8008AEDCGlobal;

typedef struct Fn8008AEDCRecord {
    u8 pad0[0x80];
    s16 value;
} Fn8008AEDCRecord;

extern Fn8008AEDCGlobal game_progress;

int battle_ai_vyse_level_leads_by_4(int unused, Fn8008AEDCRecord *record) {
    s16 recordValue = record->value;
    s8 globalValue = game_progress.value;

    (void)unused;
    if (globalValue - recordValue >= 4) {
        return 1;
    }
    return 0;
}
