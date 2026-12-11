typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    s8 index;
    char pad1[0x37];
    s32 value;
    s16 actions[3];
    s8 state;
    char pad43[0xad];
    u32 flags;
    char padf4[0xe8];
    void *action_data;
} BattleActorResolveQueuedActionsObjState;

typedef struct {
    char pad0[0x4c];
    BattleActorResolveQueuedActionsObjState *state;
} BattleActorResolveQueuedActionsObjMid;

typedef struct {
    char pad0[0x24];
    BattleActorResolveQueuedActionsObjMid *mid;
} BattleActorResolveQueuedActionsObjContext;

extern void battle_status_window_set_pending_step(s16 index, s32 value);
extern void battle_status_window_clear_or_latch_mask(s16 index, unsigned short mask, s32 mode);
extern void battle_slot_set_activity_mode_guarded();
extern void battle_status_window_set_mask_gated(unsigned char index, s32 action);
extern void battle_status_window_set_step_gated(unsigned char index, s32 state);
extern void battle_status_window_show_or_hide_gated(unsigned char index, s32 state);

void battle_actor_resolve_queued_actions(BattleActorResolveQueuedActionsObjContext *context, s32 clear_flag, s32 action) {
    BattleActorResolveQueuedActionsObjState *state;
    s16 i;

    state = context->mid->state;
    if ((s16)action != 0) {
        battle_slot_set_activity_mode_guarded(state->index, 1, action, 1);
    } else {
        battle_status_window_show_or_hide_gated(state->index, 1);
    }

    if (state->action_data != 0) {
        switch (state->state) {
        case 6:
            if (state->value >= 0) {
                battle_status_window_set_pending_step(state->index, state->value);
            }
            battle_status_window_set_step_gated(state->index, 6);
            battle_status_window_clear_or_latch_mask(state->index, 0xfd, 1);
            break;
        case 2:
            battle_status_window_set_step_gated(state->index, 3);
            if (state->value >= 0) {
                battle_status_window_set_pending_step(state->index, state->value);
            } else {
                battle_status_window_set_pending_step(state->index, 0);
            }
            break;
        case 1:
            if (state->value >= 0) {
                battle_status_window_set_pending_step(state->index, -state->value);
            } else {
                battle_status_window_set_pending_step(state->index, 0);
            }
        case 0:
            battle_status_window_set_step_gated(state->index, 6);
            battle_status_window_clear_or_latch_mask(state->index, 0x700, 1);
            break;
        case 8:
            if (state->value >= 0) {
                battle_status_window_set_pending_step(state->index, state->value);
            } else {
                battle_status_window_set_pending_step(state->index, 0);
            }
            battle_status_window_set_step_gated(state->index, 6);
            battle_status_window_clear_or_latch_mask(state->index, 0xff, 1);
            break;
        case 4:
            if (state->value >= 0) {
                battle_status_window_set_step_gated(state->index, 4);
                battle_status_window_set_pending_step(state->index, -state->value);
            } else {
                battle_status_window_set_step_gated(state->index, 5);
            }
            battle_status_window_clear_or_latch_mask(state->index, 0x7fb, 0);
            battle_status_window_set_mask_gated(state->index, 4);
            break;
        case 5:
            if (state->value >= 0) {
                battle_status_window_set_step_gated(state->index, 4);
                battle_status_window_set_pending_step(state->index, -state->value);
            } else {
                battle_status_window_set_step_gated(state->index, 5);
            }
            battle_status_window_clear_or_latch_mask(state->index, 0x7ff, 0);
            battle_status_window_set_mask_gated(state->index, 2);
            break;
        case 3:
            if (state->value >= 0) {
                battle_status_window_set_step_gated(state->index, 4);
                battle_status_window_set_pending_step(state->index, -state->value);
            } else {
                battle_status_window_set_step_gated(state->index, 5);
            }
            for (i = 0; i < 3; i++) {
                switch (state->actions[i]) {
                case 3:
                case 4:
                case 62:
                    battle_status_window_set_mask_gated(state->index, 1);
                    break;
                case 63:
                    battle_status_window_set_mask_gated(state->index, 0x100);
                case 9:
                case 10:
                case 69:
                    battle_status_window_set_mask_gated(state->index, 8);
                    break;
                case 11:
                case 70:
                    battle_status_window_set_mask_gated(state->index, 0x10);
                    break;
                case 12:
                case 13:
                case 71:
                    battle_status_window_set_mask_gated(state->index, 0x20);
                    break;
                case 14:
                case 72:
                    battle_status_window_set_mask_gated(state->index, 0x40);
                    break;
                case 15:
                    battle_status_window_set_mask_gated(state->index, 1);
                    battle_status_window_set_mask_gated(state->index, 8);
                    battle_status_window_set_mask_gated(state->index, 0x20);
                    break;
                case 20:
                    battle_status_window_set_mask_gated(state->index, 0x400);
                    break;
                case 21:
                    battle_status_window_set_mask_gated(state->index, 0x200);
                    break;
                case 26:
                case 73:
                    battle_status_window_set_mask_gated(state->index, 0x80);
                    break;
                case 27:
                case 28:
                    battle_status_window_set_step_gated(state->index, 6);
                    battle_status_window_clear_or_latch_mask(state->index, 2, 1);
                    break;
                case 33:
                    battle_status_window_set_mask_gated(state->index, 0x100);
                    break;
                }
                state->actions[i] = -1;
            }
            break;
        }
    }

    if (clear_flag != 0) {
        state->flags &= ~0x08000000u;
    }
    state->value = -1;
    state->state = -1;
}
