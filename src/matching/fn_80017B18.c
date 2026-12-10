typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80017B18State {
    s8 id_00;
    u8 pad_01[5];
    s16 kind_06;
    s16 value_08;
    u8 pad_0A[8];
    s16 phase_12;
    u8 pad_14[0xD0];
    s16 target_E4;
    u8 pad_E6[0x0A];
    s32 flags_F0;
    u8 pad_F4[0x40];
    s32 flag_134;
    s16 wait_138;
} Fn80017B18State;

typedef struct Fn80017B18Route {
    u8 pad_00[0x30];
    void *path_30;
} Fn80017B18Route;

typedef struct Fn80017B18Middle {
    u8 pad_00[0x10];
    Fn80017B18Route *route_10;
    u8 pad_14[0x38];
    Fn80017B18State *state_4C;
} Fn80017B18Middle;

typedef struct Fn80017B18Object {
    u8 pad_00[0x24];
    Fn80017B18Middle *middle_24;
} Fn80017B18Object;

typedef struct Fn80017B18Globals {
    u8 pad_00[0x68];
    u32 busy_68;
} Fn80017B18Globals;

extern Fn80017B18Globals battle_state;

extern s32 battle_actor_id_is_current(s16 id);
extern s32 battle_registry_resources_loaded(void);
extern void battle_wait_fallback_hook_empty(void);
extern s32 battle_actor_choose_record_for_motion(Fn80017B18Object *object, s16 kind, s16 *out, s16 value);
extern s32 battle_character_restart_looping_motion(Fn80017B18Object *object);
extern s32 battle_record_find_entry_30032(Fn80017B18Object *object, void *path);
extern void battle_actor_route_dispatch(Fn80017B18Object *object);
extern s32 battle_actor_move_finished(Fn80017B18Object *object);
extern void battle_character_draw_for_record(Fn80017B18Object *object, s16 value);

void battle_character_turn_start_task(Fn80017B18Object *object)
{
    Fn80017B18State *state;
    s32 ready;
    s16 slot;

    ready = 0;
    state = object->middle_24->state_4C;
    if (battle_actor_id_is_current(state->id_00)) {
        ready = 1;
    }
    switch (state->phase_12) {
    case 0:
        state->flags_F0 &= ~0x10000000;
        state->phase_12 = 1;
    case 1:
        if (ready && battle_state.busy_68 == 0) {
            if (battle_registry_resources_loaded()) {
                state->phase_12 = 2;
            } else {
                battle_wait_fallback_hook_empty();
                break;
            }
        } else {
            state->phase_12 = 2;
        }
    case 2:
        battle_actor_choose_record_for_motion(object, state->kind_06, &slot, state->value_08);
        battle_character_restart_looping_motion(object);
        state->phase_12 = 3;
    case 3:
        state->wait_138 = battle_record_find_entry_30032(object, object->middle_24->route_10->path_30);
        state->phase_12 = 4;
    case 4:
        if (state->wait_138 != 0) {
            state->wait_138--;
            break;
        }
        state->phase_12 = 5;
    case 5:
        state->flags_F0 |= 0x10000000;
        battle_actor_route_dispatch(object);
        state->phase_12 = 6;
    case 6:
        switch ((s8)battle_actor_move_finished(object)) {
        case 1:
        case 2:
            state->phase_12 = 7;
            state->flag_134 = 1;
            break;
        }
        break;
    case 7:
        break;
    }
    switch (state->phase_12) {
    case 1:
        break;
    default:
        battle_character_draw_for_record(object, state->target_E4);
        break;
    }
}
