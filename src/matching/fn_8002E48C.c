typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleActorResolveQueuedActionsSecondState {
    u8 index;
    char pad_01[0x3B];
    s16 actions[3];
    u8 selected;
    char pad_43[0xA9];
    u32 flags_ec;
    u32 flags_f0;
    u32 flags_f4;
    char pad_f8[0xE4];
    void *action_data;
} BattleActorResolveQueuedActionsSecondState;

typedef struct BattleActorResolveQueuedActionsSecondMiddle {
    char pad_00[0x4C];
    BattleActorResolveQueuedActionsSecondState *state;
} BattleActorResolveQueuedActionsSecondMiddle;

typedef struct BattleActorResolveQueuedActionsSecondContext {
    char pad_00[0x24];
    BattleActorResolveQueuedActionsSecondMiddle *middle;
} BattleActorResolveQueuedActionsSecondContext;

extern void battle_actor_apply_action_value(BattleActorResolveQueuedActionsSecondContext *context, s8 action);
extern void battle_status_window_show_or_hide_gated(u8 index, s32 state);

void battle_actor_resolve_queued_actions_second(BattleActorResolveQueuedActionsSecondContext *context) {
    BattleActorResolveQueuedActionsSecondState *state = context->middle->state;
    s8 i;
    s8 selected = 2;

    if ((state->flags_ec & 0x00100000u) != 0) {
        return;
    }

    if (state->action_data != 0) {
        if ((state->flags_f0 & 0x08000000u) != 0) {
            i = 0;
            while (i < 3) {
                switch (state->actions[i] + 1) {
                case 0:
                    break;
                case 30:
                case 31:
                    selected = 6;
                    i = 99;
                    break;
                case 17:
                    selected = 0;
                    i = 99;
                    break;
                case 18:
                    selected = 1;
                    i = 99;
                    break;
                case 28:
                case 29:
                case 48:
                    selected = 8;
                    i = 99;
                    break;
                case 9:
                    selected = 4;
                    i = 99;
                    break;
                case 7:
                    selected = 5;
                    i = 99;
                    break;
                case 4:
                case 5:
                case 6:
                case 8:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                case 21:
                case 22:
                case 27:
                case 34:
                case 45:
                case 49:
                case 50:
                case 63:
                case 64:
                case 69:
                case 70:
                case 71:
                case 72:
                case 73:
                case 74:
                    selected = 3;
                    break;
                default:
                    selected = 2;
                    break;
                }
                i++;
            }

            if ((state->flags_f4 & 0x00800000u) != 0) {
                selected = 9;
            }
            state->selected = selected;
            if ((state->flags_f0 & 0x00800000u) == 0) {
                battle_actor_apply_action_value(context, selected);
            }
        }
    } else if ((state->flags_f0 & 0x00800000u) == 0) {
        battle_status_window_show_or_hide_gated(state->index, 1);
    } else {
        state->flags_f0 &= ~0x00800000u;
        state->flags_f0 |= 0x08000000u;
    }
}
