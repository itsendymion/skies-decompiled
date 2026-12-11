typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct ShipRouteStateTaskState ShipRouteStateTaskState;
typedef struct ShipRouteStateTaskOwner ShipRouteStateTaskOwner;

struct ShipRouteStateTaskState {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    ShipRouteStateTaskOwner *owner_24;
};

struct ShipRouteStateTaskOwner {
    u8 pad_00[0x20C];
    s32 field_20C;
};

extern s32 ship_round_counter;
extern s32 ship_rounds_per_turn;
extern const f32 lbl_8034A398;

extern void actor_script_state_create(ShipRouteStateTaskState *state);
extern s32 script_actor_step(ShipRouteStateTaskOwner *owner);
extern void actor_script_state_free(ShipRouteStateTaskOwner *owner);
extern void route_task_release(ShipRouteStateTaskState *state);
extern void actor_switch_motion(s32 index, ShipRouteStateTaskOwner *owner, f32 value);

void ship_route_state_task(ShipRouteStateTaskState *state)
{
    ShipRouteStateTaskOwner *owner = state->owner_24;

    switch (state->state_19) {
    case 0:
    case 0xFE:
        actor_script_state_create(state);
        owner->field_20C = -1;
        state->state_19 = 1;
        break;
    case 1:
        if (script_actor_step(state->owner_24) == 0) {
            if (owner->field_20C != ship_round_counter) {
                owner->field_20C = ship_round_counter;
                actor_switch_motion(ship_round_counter % ship_rounds_per_turn,
                            owner,
                            lbl_8034A398);
            }
        }
        break;
    case 0xFF:
        actor_script_state_free(owner);
        route_task_release(state);
        break;
    }
}
