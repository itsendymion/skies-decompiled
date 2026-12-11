typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActionReviveFullHpState {
    unsigned char pad_00[0x3C];
    s32 position;
    unsigned char pad_40[4];
    s16 value;
} BattleActionReviveFullHpState;

typedef struct BattleActionReviveFullHpObject {
    unsigned char pad_00[0x24];
    BattleActionReviveFullHpState *state;
} BattleActionReviveFullHpObject;

typedef struct BattleActionReviveFullHpSource {
    unsigned char pad_00[0x18];
    s32 position;
    u32 flags;
} BattleActionReviveFullHpSource;

typedef struct BattleActionReviveFullHpFlag20 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[0x17];
} BattleActionReviveFullHpFlag20;

typedef struct BattleActionReviveFullHpFlag10 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[7];
} BattleActionReviveFullHpFlag10;

extern BattleActionReviveFullHpObject *battle_piece_tasks[];
extern BattleActionReviveFullHpSource *battle_members[];
extern BattleActionReviveFullHpFlag20 battle_command_records[];
extern BattleActionReviveFullHpFlag10 battle_slots[];

void battle_action_revive_full_hp(int unused0, s16 index, int unused2, s8 value)
{
    battle_piece_tasks[index]->state->position = -1;

    if (!(battle_members[index]->flags & 0x2100)) {
        battle_piece_tasks[index]->state->value = -1;
        return;
    }

    battle_piece_tasks[index]->state->value = value;
    battle_piece_tasks[index]->state->position = battle_members[index]->position;
    battle_command_records[index].active = 1;
    battle_slots[index].active = 1;
    (void)unused0;
    (void)unused2;
}
