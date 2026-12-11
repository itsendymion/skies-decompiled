typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef enum BattleActionEffectCodesFrom12Bool {
    BOOL_8006A1F4_FALSE,
    BOOL_8006A1F4_TRUE
} BattleActionEffectCodesFrom12Bool;

typedef struct BattleActionEffectCodesFrom12State {
    unsigned char pad_00[0x3C];
    s32 position;
    unsigned char pad_40[4];
    s16 value;
} BattleActionEffectCodesFrom12State;

typedef struct BattleActionEffectCodesFrom12Object {
    unsigned char pad_00[0x24];
    BattleActionEffectCodesFrom12State *state;
} BattleActionEffectCodesFrom12Object;

typedef struct BattleActionEffectCodesFrom12Source {
    unsigned char pad_00[0x0E];
    s16 codeMask;
    unsigned char pad_10[0x0C];
    u32 flags;
} BattleActionEffectCodesFrom12Source;

extern BattleActionEffectCodesFrom12Object *battle_piece_tasks[];
extern BattleActionEffectCodesFrom12Source *battle_members[];

extern void battle_action_status_roll(int arg0, s16 index, int arg2, s8 value);

void battle_action_effect_codes_from_12(int arg0, s16 index, int arg2, s8 value)
{
    BattleActionEffectCodesFrom12Source *source = battle_members[index];

    if (!(source->flags & 0x6100)) {
        BattleActionEffectCodesFrom12Bool codeBlocked =
            (source->codeMask & (1 << (value - 0x12))) != 0;

        if (!codeBlocked) {
            switch (value) {
            case 0x14:
            case 0x15:
                if (!(source->codeMask & 0x100)) {
                    battle_piece_tasks[index]->state->value = value;
                    battle_piece_tasks[index]->state->position = -1;
                    return;
                }
                break;
            default:
                battle_action_status_roll(arg0, index, arg2, value);
                return;
            }
        }
    }

    battle_piece_tasks[index]->state->value = -1;
    battle_piece_tasks[index]->state->position = -1;
}
