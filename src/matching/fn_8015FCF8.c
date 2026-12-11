typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ActorRouteAnimationRateRoute {
    u32 pad_00;
    u32 value_04;
} ActorRouteAnimationRateRoute;

typedef struct ActorRouteAnimationRateState {
    u8 pad_000[0xE8];
    ActorRouteAnimationRateRoute *current_E8;
    u8 pad_0EC[4];
    ActorRouteAnimationRateRoute *previous_F0;
    u8 pad_0F4[0x18C - 0xF4];
    f32 value_18C;
    f32 value_190;
    u8 pad_194[4];
    u32 changed_198;
    u32 flag_19C;
    f32 value_1A0;
    f32 value_1A4;
    f32 value_1A8;
} ActorRouteAnimationRateState;

extern const f32 lbl_8034AA80;
extern const f32 lbl_8034AA88;
extern const f32 lbl_8034AA8C;
extern ActorRouteAnimationRateRoute *route_chain_list_word(ActorRouteAnimationRateState *state, s32 index);

s32 actor_route_animation_rate(s32 index, ActorRouteAnimationRateState *state, f32 value, f32 divisor) {
    ActorRouteAnimationRateRoute *current = route_chain_list_word(state, index);

    if (current == 0) {
        state->previous_F0 = state->current_E8;
        state->current_E8 = 0;
        state->value_190 = lbl_8034AA80;
        state->flag_19C = 1;
        state->changed_198 = 1;
        return 0;
    }

    {
        f32 previous_value = state->value_190;

        state->changed_198 = 0;
        state->value_190 = value;
        state->previous_F0 = state->current_E8;
        state->current_E8 = current;
        state->value_1A0 = state->value_18C;
        state->value_18C = lbl_8034AA80;
        state->value_1A4 = lbl_8034AA80;

        if (lbl_8034AA80 != previous_value &&
            lbl_8034AA80 != state->value_1A0) {
            state->flag_19C = 0;
        } else if (state->previous_F0 != 0) {
            state->flag_19C = 0;
        } else {
            state->flag_19C = 1;
        }

        if (lbl_8034AA80 > value) {
            state->value_18C = (f32)state->current_E8->value_04 - lbl_8034AA88;
        }

        if (lbl_8034AA80 != divisor) {
            state->value_1A8 = lbl_8034AA88 / divisor;
        } else {
            state->value_1A8 = lbl_8034AA8C;
            state->flag_19C = 1;
        }
    }

    return 1;
}
