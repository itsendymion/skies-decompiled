typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleActionRestoreAllHpTwinMiddle {
    unsigned char pad_00[0x3C];
    s32 delta;
    unsigned char pad_40[4];
    s16 value;
} BattleActionRestoreAllHpTwinMiddle;

typedef struct BattleActionRestoreAllHpTwinEntity {
    unsigned char pad_00[0x24];
    BattleActionRestoreAllHpTwinMiddle *middle;
} BattleActionRestoreAllHpTwinEntity;

typedef struct BattleActionRestoreAllHpTwinData {
    unsigned char pad_00[0x14];
    s32 first;
    s32 second;
} BattleActionRestoreAllHpTwinData;

typedef struct BattleActionRestoreAllHpTwinFlag20 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[0x17];
} BattleActionRestoreAllHpTwinFlag20;

typedef struct BattleActionRestoreAllHpTwinFlag10 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[7];
} BattleActionRestoreAllHpTwinFlag10;

extern BattleActionRestoreAllHpTwinEntity *battle_piece_tasks[];
extern BattleActionRestoreAllHpTwinData *battle_members[];
extern BattleActionRestoreAllHpTwinFlag20 battle_command_records[];
extern BattleActionRestoreAllHpTwinFlag10 battle_slots[];

void battle_action_restore_all_hp_twin(int unused0, s16 index, int unused2, s8 value)
{
    s32 delta = battle_members[index]->second - battle_members[index]->first;

    battle_command_records[index].active = 1;
    battle_slots[index].active = 1;
    battle_piece_tasks[index]->middle->delta = delta;
    battle_piece_tasks[index]->middle->value = value;
    (void)unused0;
    (void)unused2;
}
