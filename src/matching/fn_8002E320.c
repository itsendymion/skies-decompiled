typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActorApplyActionValueState {
    s8 index;
    char pad_01[0x33];
    s16 action;
    char pad_36[2];
    s32 value;
    s16 queued_actions[3];
    s8 state;
    char pad_43[0xAD];
    u32 flags;
} BattleActorApplyActionValueState;

typedef struct BattleActorApplyActionValueHolder {
    char pad_00[0x4C];
    BattleActorApplyActionValueState *state;
} BattleActorApplyActionValueHolder;

typedef struct BattleActorApplyActionValueContext {
    char pad_00[0x24];
    BattleActorApplyActionValueHolder *holder;
} BattleActorApplyActionValueContext;

extern s32 battle_action_reverses_value(s8 action);
extern s32 battle_action_is_1f_or_20(s8 action);
extern void battle_status_window_show_or_hide_gated(u8 index, s32 state);
extern void battle_status_window_set_step_gated(u8 index, s32 state);
extern void battle_status_window_set_pending_step(s16 index, s32 value);
extern void battle_actor_start_action_work(BattleActorApplyActionValueContext *context, s8 action);

void battle_actor_apply_action_value(BattleActorApplyActionValueContext *context, s8 action) {
    s32 value = 0;
    s32 reverse = 0;
    BattleActorApplyActionValueState *state = context->holder->state;

    switch (state->state) {
    case 5:
        if (state->value > 0) {
            reverse = 1;
        }
        break;
    default:
        reverse = battle_action_reverses_value((s8)state->action);
        break;
    }

    if (reverse != 0 || battle_action_is_1f_or_20((s8)state->action) != 0) {
        value = state->value;
        if (value < 0) {
            value = 0;
        }

        battle_status_window_show_or_hide_gated(state->index, 1);
        battle_status_window_set_step_gated(state->index, 4);

        if (state->action == 0x42 && (s8)state->index < 4) {
            reverse = 0;
        }
        if (reverse != 0) {
            value *= -1;
        }

        battle_status_window_set_pending_step(state->index, value);
        state->value = -1;
    } else if ((s8)action != 9) {
        BattleActorApplyActionValueState *cursor = state;
        s8 i = 0;

        while (i < 3) {
            if (cursor->queued_actions[0] >= 0) {
                value = (s8)(value + 1);
            }
            cursor = (BattleActorApplyActionValueState *)((char *)cursor + 2);
            i++;
        }
        if ((s8)value == 0) {
            action = 7;
        }
    }

    if ((s8)action != 2 && (state->flags & 0x04000000) == 0) {
        battle_actor_start_action_work(context, action);
    }
}
