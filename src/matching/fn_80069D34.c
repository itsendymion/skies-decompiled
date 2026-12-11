typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleActionRestoreAllSpiritState {
    unsigned char pad_00[0x3C];
    s32 delta;
    unsigned char pad_40[4];
    s16 value;
} BattleActionRestoreAllSpiritState;

typedef struct BattleActionRestoreAllSpiritObject {
    unsigned char pad_00[0x24];
    BattleActionRestoreAllSpiritState *state;
} BattleActionRestoreAllSpiritObject;

typedef struct BattleActionRestoreAllSpiritSource {
    unsigned char pad_00[6];
    s16 first;
    s16 second;
} BattleActionRestoreAllSpiritSource;

typedef struct BattleActionRestoreAllSpiritFlag20 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[0x17];
} BattleActionRestoreAllSpiritFlag20;

typedef struct BattleActionRestoreAllSpiritFlag10 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[7];
} BattleActionRestoreAllSpiritFlag10;

extern BattleActionRestoreAllSpiritObject *battle_piece_tasks[];
extern BattleActionRestoreAllSpiritFlag20 battle_command_records[];
extern BattleActionRestoreAllSpiritFlag10 battle_slots[];
extern BattleActionRestoreAllSpiritSource *party_spirit;

void battle_action_restore_all_spirit(int unused0, s16 index, int unused2, s8 value) {
    BattleActionRestoreAllSpiritState *state = battle_piece_tasks[index]->state;

    state->delta = party_spirit->first - party_spirit->second;
    battle_piece_tasks[index]->state->value = value;
    battle_command_records[index].active = 1;
    battle_slots[index].active = 1;
    (void)unused0;
    (void)unused2;
}
