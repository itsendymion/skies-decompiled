typedef signed short s16;
typedef signed int s32;

typedef struct BattleActionDamageOnRollBitsState {
    char pad_00[0x3c];
    s32 position;
    char pad_40[4];
    s16 value;
} BattleActionDamageOnRollBitsState;

typedef struct BattleActionDamageOnRollBitsObject {
    char pad_00[0x24];
    BattleActionDamageOnRollBitsState *state;
} BattleActionDamageOnRollBitsObject;

extern BattleActionDamageOnRollBitsObject *battle_piece_tasks[];

extern s32 flags_count_set_of_22(void);
extern void battle_action_resolve_power(s32 arg0, s16 index, s32 arg2, s32 value);
extern void battle_action_damage(s32 arg0, s16 index, s32 arg2, s32 value);

static inline void invalidate_state(s32 index) {
    battle_piece_tasks[index]->state->value = -1;
    battle_piece_tasks[index]->state->position = -1;
}

void battle_action_damage_on_roll_bits(s32 arg0, s16 index, s32 arg2) {
    s32 flags = flags_count_set_of_22();

    if (index <= 3) {
        if (flags & 0xFF00) {
            battle_action_resolve_power(arg0, index, arg2, 0x1F);
        } else {
            invalidate_state(index);
        }
    } else if (flags & 0xFF) {
        battle_action_damage(arg0, index, arg2, 0);
    } else {
        invalidate_state(index);
    }
}
