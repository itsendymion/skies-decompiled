typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleActionRestoreAllHpState {
    unsigned char pad_00[0x3C];
    s32 delta;
    unsigned char pad_40[4];
    s16 value;
} BattleActionRestoreAllHpState;

typedef struct BattleActionRestoreAllHpObject {
    unsigned char pad_00[0x24];
    BattleActionRestoreAllHpState *state;
} BattleActionRestoreAllHpObject;

typedef struct BattleActionRestoreAllHpSource {
    unsigned char pad_00[0x14];
    s32 first;
    s32 second;
} BattleActionRestoreAllHpSource;

typedef struct BattleActionRestoreAllHpFlag20 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[0x17];
} BattleActionRestoreAllHpFlag20;

typedef struct BattleActionRestoreAllHpFlag10 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[7];
} BattleActionRestoreAllHpFlag10;

extern BattleActionRestoreAllHpObject *battle_piece_tasks[];
extern BattleActionRestoreAllHpFlag20 battle_command_records[];
extern BattleActionRestoreAllHpFlag10 battle_slots[];
extern BattleActionRestoreAllHpSource *battle_members[];

void battle_action_restore_all_hp(int unused0, s16 index, int unused2, s8 value)
{
    battle_piece_tasks[index]->state->delta =
        battle_members[index]->second - battle_members[index]->first;
    battle_piece_tasks[index]->state->value = value;
    battle_command_records[index].active = 1;
    battle_slots[index].active = 1;
    (void)unused0;
    (void)unused2;
}
