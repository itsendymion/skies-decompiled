typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActorActionWorkItemSource {
    s8 id_00;
    char pad_01[0x37];
    s32 amount_38;
    s16 actions_3C[3];
    char pad_42[6];
    s8 other_id_48;
    char pad_49[7];
    s32 flags_50;
    char pad_54[0x1C];
    s32 ready_70;
    char pad_74[0x7C];
    u32 flags_F0;
    char pad_F4[0xE8];
    void *live_1DC;
} BattleActorActionWorkItemSource;

typedef struct BattleActorActionWorkItemPath {
    char pad_00[0xC];
    char name_0C[1];
} BattleActorActionWorkItemPath;

typedef struct BattleActorActionWorkItemInner {
    char pad_00[0x10];
    BattleActorActionWorkItemPath *path_10;
    char pad_14[0x38];
    BattleActorActionWorkItemSource *source_4C;
} BattleActorActionWorkItemInner;

typedef struct BattleActorActionWorkItemContext {
    char pad_00[0x24];
    BattleActorActionWorkItemInner *inner_24;
} BattleActorActionWorkItemContext;

/* Payload allocated by battle_actor_start_action_work. */
typedef struct BattleActorActionWorkItemPayload {
    s8 action_00;
    s8 actor_id_01;
    s16 actions_02[3];
    s16 timer_08;
    char pad_0A[2];
    BattleActorActionWorkItemContext *context_0C;
} BattleActorActionWorkItemPayload;

/* Scheduler task; task_run_scheduler_pass calls the callback with the task in r3. */
typedef struct BattleActorActionWorkItemTask {
    char pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    char pad_1A[0xA];
    BattleActorActionWorkItemPayload *payload_24;
} BattleActorActionWorkItemTask;

typedef struct BattleActorActionWorkItemOwnerInner {
    char pad_00[0x3C];
    u32 flags_3C;
} BattleActorActionWorkItemOwnerInner;

typedef struct BattleActorActionWorkItemOwner {
    char pad_00[0x24];
    BattleActorActionWorkItemOwnerInner *inner_24;
} BattleActorActionWorkItemOwner;

typedef struct BattleActorActionWorkItemGlobals {
    char pad_00[0xC];
    s32 value_0C;
    char pad_10[0x5C];
    s32 flags_6C;
    char pad_70[0x84];
    u32 actor_mask_F4;
    char pad_F8[0x88];
    s32 value_180;
    char pad_184[0x40];
    s32 count_1C4;
} BattleActorActionWorkItemGlobals;

extern BattleActorActionWorkItemGlobals battle_state;
extern BattleActorActionWorkItemOwner *battle_debug_root;
extern s32 current_battle_phase;
extern s16 battle_slot_wait_bits;

extern int battle_character_exists(int value);
extern s16 battle_resources_pending_total(s32);
extern s16 battle_slot_activity_mode(s16 index);
extern void battle_status_window_set_state(s8 value, int state);
extern void battle_status_window_setters(s8 value, u16 other);
extern void battle_status_window_clear_or_latch_mask(s16 index, u16 mask, s32 mode);
extern void battle_status_window_set_pending_step(s16 index, s32 value);
extern void battle_status_window_clear_activity(s16 index);
extern void battle_status_window_mark_active(s16 index);
extern void battle_match_dispatch_list_nodes(void *actor, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 battle_slot_payload_pointer(s32 index);
extern s8 battle_name_classify_six_pairs(char *name);
extern s8 battle_side_with_characters_left(void);
extern void battle_slot_dispatch_missing_capabilities(int index);
/* Retail forwards the zero-extended byte; battle_character_find_by_id sign-extends it. */
extern void battle_member_copy_colour(int index);

/* Same bodies as the unit's battle_status_window_set_step_gated, battle_status_window_set_mask_gated and battle_status_window_show_or_hide_gated. */
static inline void set_actor_state(u8 value, int state)
{
    BattleActorActionWorkItemOwner *owner = battle_debug_root;

    if ((owner != 0 && (owner->inner_24->flags_3C & 0x10) != 0) ||
        (owner == 0 && (s8)value >= 0)) {
        battle_status_window_set_state((s8)value, state);
    }
}

static inline void set_actor_mask(u8 value, int other)
{
    BattleActorActionWorkItemOwner *owner = battle_debug_root;

    if ((owner != 0 && (owner->inner_24->flags_3C & 0x10) != 0) ||
        (owner == 0 && (s8)value >= 0)) {
        battle_status_window_setters((s8)value, (u16)other);
    }
}

static inline void activate_actor(u8 value, int state)
{
    BattleActorActionWorkItemOwner *owner = battle_debug_root;

    if ((owner != 0 && (owner->inner_24->flags_3C & 0x10) != 0) ||
        (owner == 0 && (s8)value >= 0)) {
        s8 index = (s8)value;
        s16 kind = battle_slot_activity_mode(index);

        if (kind >= 3 || kind < 1) {
            if (state != 0) {
                if (current_battle_phase >= 10 || current_battle_phase < 7) {
                    battle_status_window_mark_active(index);
                }
            } else {
                battle_status_window_clear_activity(index);
            }
        }
    }
}

void battle_actor_action_work_item(BattleActorActionWorkItemTask *task)
{
    BattleActorActionWorkItemPayload *payload = task->payload_24;
    BattleActorActionWorkItemSource *source;
    s16 i;
    int pending = -1;

    if (task->state_19 != 0 && battle_character_exists(payload->actor_id_01) == 0) {
        task->state_19 = 6;
        source = 0;
    } else {
        source = task->payload_24->context_0C->inner_24->source_4C;
        if (source->live_1DC == 0) {
            task->state_19 = 6;
        }
    }

    switch (task->state_19) {
    case 0:
        battle_slot_wait_bits |= 1 << source->id_00;
        source->flags_50 |= 0x01000000;
        payload->actor_id_01 = source->id_00;
        battle_state.actor_mask_F4 |= 1 << payload->actor_id_01;
        if (current_battle_phase != 5) {
            break;
        }
        if (battle_resources_pending_total(1) != 0 && !(battle_state.flags_6C & 0x20000000)) {
            break;
        }
        if (source->ready_70 == 0) {
            break;
        }
        task->state_19 = 1;
        battle_state.flags_6C |= 0x20000000;
        /* fall through */
    case 1:
        task->state_19 = 3;
        activate_actor(source->id_00, 1);
        switch (payload->action_00) {
        case 9:
            activate_actor(source->id_00, 0);
            battle_match_dispatch_list_nodes(task->payload_24->context_0C, 33, -1,
                        battle_state.value_0C, battle_state.value_180);
            task->state_19 = 2;
            /* fall through */
        case 7: {
            u8 id = source->id_00;

            set_actor_state(id, 9);
            activate_actor(id, 1);
            break;
        }
        case 6:
            set_actor_state(source->id_00, 6);
            battle_status_window_clear_or_latch_mask(source->id_00, 0xFD, 1);
            break;
        case 1:
            if (source->amount_38 >= 0) {
                battle_status_window_set_pending_step(source->id_00, -source->amount_38);
            } else {
                battle_status_window_set_pending_step(source->id_00, 0);
            }
            /* fall through */
        case 0:
            set_actor_state(source->id_00, 6);
            battle_status_window_clear_or_latch_mask(source->id_00, 0x700, 1);
            break;
        case 8:
            if (source->amount_38 >= 0) {
                battle_status_window_set_pending_step(source->id_00, source->amount_38);
            } else {
                battle_status_window_set_pending_step(source->id_00, 0);
            }
            set_actor_state(source->id_00, 6);
            battle_status_window_clear_or_latch_mask(source->id_00, 0xFF, 1);
            break;
        case 4:
            battle_status_window_clear_or_latch_mask(source->id_00, 0x7FB, 0);
            set_actor_mask(source->id_00, 4);
            pending = 22;
            break;
        case 5:
            if (source->amount_38 >= 0) {
                set_actor_state(source->id_00, 4);
                battle_status_window_set_pending_step(source->id_00, -source->amount_38);
            } else {
                set_actor_state(source->id_00, 5);
            }
            battle_status_window_clear_or_latch_mask(source->id_00, 0x7FF, 0);
            set_actor_mask(source->id_00, 2);
            break;
        case 3:
            for (i = 0; i < 3; i++) {
                switch (payload->actions_02[i]) {
                case 48:
                case 49:
                    set_actor_state(source->id_00, 10);
                    break;
                case 44:
                    set_actor_state(source->other_id_48, 4);
                    break;
                default:
                    if (payload->actions_02[i] >= 0) {
                        set_actor_state(source->id_00, 5);
                    }
                    break;
                }

                switch (payload->actions_02[i]) {
                case 48:
                case 49:
                    battle_status_window_set_pending_step(source->id_00, source->amount_38);
                    break;
                case 44: {
                    s16 value = battle_slot_payload_pointer(source->id_00);

                    activate_actor(source->other_id_48, 1);
                    battle_status_window_set_pending_step(source->other_id_48, value);
                    task->state_19 = 4;
                    break;
                }
                case 3:
                case 4:
                case 62:
                    set_actor_mask(source->id_00, 1);
                    pending = 20;
                    break;
                case 63:
                    set_actor_mask(source->id_00, 0x100);
                    /* fall through */
                case 9:
                case 10:
                case 69:
                    set_actor_mask(source->id_00, 8);
                    pending = 23;
                    break;
                case 11:
                case 70:
                    set_actor_mask(source->id_00, 0x10);
                    pending = 24;
                    break;
                case 12:
                case 13:
                case 71:
                    set_actor_mask(source->id_00, 0x20);
                    pending = 25;
                    break;
                case 14:
                case 72:
                    set_actor_mask(source->id_00, 0x40);
                    pending = 26;
                    break;
                case 20:
                    set_actor_mask(source->id_00, 0x400);
                    break;
                case 21:
                    set_actor_mask(source->id_00, 0x200);
                    break;
                case 26:
                case 73:
                    set_actor_mask(source->id_00, 0x80);
                    pending = 28;
                    break;
                case 27:
                case 28:
                    battle_status_window_clear_or_latch_mask(source->id_00, 2, 0);
                    break;
                case 33:
                    set_actor_mask(source->id_00, 0x100);
                    break;
                case 7:
                    battle_status_window_clear_or_latch_mask(source->id_00, 0x7FB, 0);
                    set_actor_mask(source->id_00, 4);
                    pending = 22;
                    break;
                case 5:
                case 6:
                case 68:
                    battle_status_window_clear_or_latch_mask(source->id_00, 0x7FD, 0);
                    set_actor_mask(source->id_00, 2);
                    pending = 21;
                    break;
                }
                source->actions_3C[i] = -1;
            }
            break;
        }

        /* Retail compares the halfword view but passes the full register. */
        if ((s16)pending != 21 && (s16)pending >= 0) {
            if (battle_name_classify_six_pairs(task->payload_24->context_0C->inner_24->path_10->name_0C) >= 0) {
                if (battle_side_with_characters_left() == 1) {
                    pending = -1;
                }
            }
        }
        if ((s16)pending >= 0) {
            switch ((s16)pending) {
            case 22:
                battle_match_dispatch_list_nodes(task->payload_24->context_0C, 30, pending,
                            battle_state.value_0C, battle_state.value_180);
                task->state_19 = 2;
                break;
            default:
                if (!(source->flags_F0 & 0x100)) {
                    battle_match_dispatch_list_nodes(task->payload_24->context_0C, 30, pending,
                                battle_state.value_0C, battle_state.value_180);
                    task->state_19 = 2;
                }
                break;
            }
        }
        break;
    case 2:
        if (battle_resources_pending_total(1) == 0) {
            task->state_19 = 5;
        }
        break;
    case 3:
        if (payload->timer_08 >= 20) {
            task->state_19 = 5;
        } else {
            payload->timer_08++;
        }
        break;
    case 4:
        if (battle_slot_activity_mode(source->other_id_48) != 3) {
            task->state_19 = 5;
        }
        break;
    case 5:
        if (battle_slot_activity_mode(source->id_00) != 3) {
            source->flags_50 &= ~0x01000000;
            battle_slot_dispatch_missing_capabilities((u8)source->id_00);
            battle_member_copy_colour((u8)source->id_00);
            task->state_19 = 6;
        }
        break;
    case 6:
        battle_slot_wait_bits &= ~(1 << payload->actor_id_01);
        battle_state.actor_mask_F4 &= ~(1 << payload->actor_id_01);
        task->flags_18 |= 0x40;
        battle_state.count_1C4--;
        break;
    }
}
