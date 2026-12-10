typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn8008AEACGlobal {
    u8 pad0[0xb];
    s8 value;
} Fn8008AEACGlobal;

typedef struct Fn8008AEACRecord {
    u8 pad0[0x80];
    s16 value;
} Fn8008AEACRecord;

extern Fn8008AEACGlobal game_progress;

int battle_ai_vyse_level_leads_by_8(int unused, Fn8008AEACRecord* record) {
    s16 recordValue = record->value;
    s8 globalValue = game_progress.value;

    (void)unused;
    if (globalValue - recordValue >= 8) {
        return 1;
    }
    return 0;
}
