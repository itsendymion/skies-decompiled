typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleSlotApplyPendingEffectState {
    char pad_00[0x37];
    s8 active;
    char pad_38[4];
    s32 field_3C;
    char pad_40[4];
    s16 field_44;
    s16 field_46;
    s16 field_48;
    s16 field_4A;
} BattleSlotApplyPendingEffectState;

typedef struct BattleSlotApplyPendingEffectObject {
    char pad_00[0x24];
    BattleSlotApplyPendingEffectState* state;
} BattleSlotApplyPendingEffectObject;

extern BattleSlotApplyPendingEffectObject* battle_piece_tasks[];
extern s8 acting_battle_slot;

extern s8 battle_slot_command_resource_byte(s16 index);
extern s32 battle_slot_is_able(s8 index);
extern void battle_effect_apply_to_slot(s16 index, s16 arg1, s16 arg2);

void battle_slot_apply_pending_effect(s16 index, s16 arg1) {
    s8 result;
    BattleSlotApplyPendingEffectState* state;

    result = battle_slot_command_resource_byte(acting_battle_slot);

    if (result != 0x1B && result != 0x1C && result != 0x2F && result != 0x27 &&
        battle_slot_is_able((s8)index) == 0) {
        return;
    }

    state = battle_piece_tasks[index]->state;
    if (state->active == 0) {
        return;
    }

    if (state->field_3C == -1 && state->field_44 == -1 &&
        state->field_46 == -1 && state->field_48 == -1 && state->field_4A == -1) {
        return;
    }

    state->active = 0;
    battle_effect_apply_to_slot(index, arg1, result);
}
