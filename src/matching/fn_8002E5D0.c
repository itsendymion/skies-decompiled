typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef struct State {
    u8 id, pad1[3], index, pad5;
    s16 mode;
    u8 pad8[0x2A];
    s16 state32, action;
    u8 pad36[2];
    s32 value38;
    s16 slots[3];
    u8 pad42[0xE];
    u32 flags50;
    u8 pad54[6], alternate;
    u8 pad5B[0x91];
    u32 flagsEC, flagsF0, flagsF4;
    u8 padF8[0xE4];
    void *resource;
} State;
typedef struct Middle {
    u8 pad0[0x3C];
    u32 flags;
    u8 pad40[0xC];
    State *state;
} Middle;
typedef struct Object {
    u8 pad0[0x24];
    Middle *middle;
} Object;
extern Object *battle_debug_root;
extern void battle_actor_commit_pending_mode(State *);
extern Object *battle_character_resolve_partner(Object *);
extern int battle_id_in_listed_groups(s16), battle_action_reverses_value(s8);
extern void battle_actor_collect_flags(Object *, u32 *), battle_pair_task_coordinated(Object *),
    battle_actor_apply_action_event(State *, s32), battle_actor_resolve_queued_actions_second(Object *);
extern void *battle_character_find_by_id(u8);
extern int battle_character_apply_mode_by_id(u8, u8, s16), battle_character_switch_event_by_id(u8, s16, u8), battle_slot_status_bits(u8, u32);
extern void battle_status_window_dispatch_gated(s32, s16), battle_reaction_mode_pick(u8, u8), battle_member_action_sound_publish(State *, u8);
static inline int no_positive_slots(State *s, u32 flags) {
    s8 i;
    if (flags & 0x08000000U) {
        for (i = 0; i < 3; i++)
            if (s->slots[i] > 0)
                return 0;
        return 1;
    }
    return 0;
}
int battle_actor_run_action_step(Object *object) {
    int enabled;
    Object *partner;
    State *peer;
    State *state;
    int done;
    u8 index;
    int hasresource;
    u8 original;
    u32 flags = 0;
    done = 0;
    hasresource = 0;
    state = object->middle->state;
    battle_actor_commit_pending_mode(state);
    partner = battle_character_resolve_partner(object);
    peer = partner->middle->state;
    index = state->index;
    if (object->middle->state->resource)
        enabled = battle_id_in_listed_groups(object->middle->state->state32);
    else if (battle_debug_root->middle->flags & 0x400)
        enabled = 1;
    else
        enabled = 0;
    if (peer->resource)
        hasresource = 1;
    flags = peer->flagsF4;
    switch (state->mode) {
    case 24:
        if (state->flagsEC & 0x80) {
            State *alternate;
            Object *target;
            original = state->index;
            state->index = state->alternate;
            target = battle_character_resolve_partner(object);
            alternate = target->middle->state;
            alternate->flagsF4 = 0;
            battle_actor_collect_flags(target, &alternate->flagsF4);
            battle_pair_task_coordinated(object);
            state->index = original;
        } else
            battle_pair_task_coordinated(object);
        break;
    case 29:
        if (state->flagsEC & 0x80) {
            original = state->index;
            state->index = state->alternate;
            partner = battle_character_resolve_partner(object);
            peer = partner->middle->state;
        }
        flags = 0;
        battle_actor_collect_flags(partner, &flags);
        {
            u8 current = state->index;
            if (battle_character_find_by_id(current)) {
                if (hasresource) {
                    battle_actor_apply_action_event(state, current);
                    if (peer->flags50 & 0x40000000U)
                        peer->flagsF0 |= 0x04000000U;
                    peer->flagsF4 = flags;
                    if ((s8)state->index == (s8)state->id && peer->value38 <= 0 &&
                        peer->slots[0] < 0 && peer->slots[1] < 0 &&
                        peer->slots[2] < 0) {
                        done = 1;
                        enabled = 0;
                    }
                }
                if (!done && battle_action_reverses_value((s8)peer->action))
                    done = battle_character_apply_mode_by_id(state->index, state->id, state->mode);
                if (enabled) {
                    if (no_positive_slots(peer, flags))
                        peer->flagsF4 |= 0x00800000U;
                    if (!done) {
                        done = battle_character_apply_mode_by_id(state->index, state->id, state->mode);
                        if (done)
                            peer->flagsEC |= 0x20;
                    }
                }
                if (!done && battle_action_reverses_value((s8)peer->action))
                    done = battle_character_apply_mode_by_id(state->index, state->id, state->mode);
                if (!done && (s8)state->index == (s8)state->id)
                    battle_actor_resolve_queued_actions_second(partner);
            }
        }
        if (state->flagsEC & 0x80)
            state->index = original;
        break;
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
        if (!(state->flagsEC & 0x100000U) && hasresource) {
            State *target;
            battle_actor_apply_action_event(state, index);
            target = partner->middle->state;
            target->flagsF4 &= 0x7BFFFFFFU;
            target->flagsF4 &= ~0x01000000U;
            if (battle_slot_status_bits(target->id, 1))
                target->flagsF4 |= 0x80000000U;
            flags = peer->flagsF4;
            if (peer->flags50 & 0x80000000U)
                flags |= 0x01000000U;
            else if (peer->flags50 & 0x40000000U)
                peer->flagsF0 |= 0x04000000U;
            else if (peer->flags50 & 0x20000000U)
                flags |= 0x04000000U;
            peer->flagsF4 = flags;
        }
        if (state->flagsEC & 0x100000U) {
            battle_reaction_mode_pick(index, state->id);
            state->flagsEC &= ~0x100000U;
            break;
        }
        if (flags & 0x01000000U) {
            if (!battle_character_switch_event_by_id(index, 13, state->id))
                battle_character_apply_mode_by_id(index, state->id, state->mode);
            battle_status_window_dispatch_gated(index, 0);
            battle_member_action_sound_publish(state, index);
            break;
        }
        {
            int result;
            if (flags & 0x04000000U) {
                switch (state->mode) {
                case 5:
                    result = battle_character_switch_event_by_id(index, 10, state->id);
                    break;
                case 4:
                case 8:
                    result = battle_character_switch_event_by_id(index, 9, state->id);
                    break;
                default:
                    result = battle_character_apply_mode_by_id(index, state->id, state->mode);
                    break;
                }
                if (battle_debug_root)
                    battle_debug_root->middle->flags &= ~0x1000U;
            } else
                result = battle_character_apply_mode_by_id(index, state->id, state->mode);
            if (enabled) {
                if (flags & 0x08000000U)
                    peer->flagsF4 |= 0x00800000U;
                else if (!result)
                    result = battle_character_apply_mode_by_id(index, state->id, state->mode);
            }
            if (!result)
                battle_character_apply_mode_by_id(index, state->id, state->mode);
        }
        break;
    case 17:
        if (battle_slot_status_bits(state->id, 0x1000))
            battle_status_window_dispatch_gated(state->id, 0);
        break;
    }
    return 1;
}
