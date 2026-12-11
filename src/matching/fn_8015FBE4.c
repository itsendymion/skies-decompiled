typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ActorSwitchAnimationItem {
    u32 value_00;
    u32 count_04;
} ActorSwitchAnimationItem;

typedef struct ActorSwitchAnimationState {
    u8 pad_000[0xE8];
    ActorSwitchAnimationItem *current_E8;
    u8 pad_EC[4];
    ActorSwitchAnimationItem *previous_F0;
    u8 pad_F4[0x98];
    f32 phase_18C;
    f32 value_190;
    u8 pad_194[4];
    int mode_198;
    int flag_19C;
    f32 previous_phase_1A0;
    f32 offset_1A4;
    f32 ratio_1A8;
} ActorSwitchAnimationState;

extern const f32 lbl_8034AA80;
extern const f32 lbl_8034AA88;
extern const f32 lbl_8034AA8C;

int actor_switch_animation(ActorSwitchAnimationItem *item, ActorSwitchAnimationState *state, f32 value,
                f32 duration) {
    if (item == 0) {
        ActorSwitchAnimationItem *previous = state->current_E8;
        ActorSwitchAnimationItem *current = 0;

        state->previous_F0 = previous;
        state->current_E8 = current;
        state->value_190 = lbl_8034AA80;
        state->flag_19C = 1;
        state->mode_198 = 1;
        return 0;
    } else {
        ActorSwitchAnimationItem *current = item;
        f32 previous_value = state->value_190;

        state->mode_198 = 0;
        state->value_190 = value;
        state->previous_F0 = state->current_E8;
        state->current_E8 = current;
        state->previous_phase_1A0 = state->phase_18C;
        state->phase_18C = lbl_8034AA80;
        state->offset_1A4 = lbl_8034AA80;
        if (lbl_8034AA80 != previous_value &&
            lbl_8034AA80 != state->previous_phase_1A0) {
            state->flag_19C = 0;
        } else if (state->previous_F0 != 0) {
            state->flag_19C = 0;
        } else {
            state->flag_19C = 1;
        }
        if (lbl_8034AA80 > value) {
            u32 count = state->current_E8->count_04;

            state->phase_18C = (f32)count - lbl_8034AA88;
        }
        if (lbl_8034AA80 != duration) {
            state->ratio_1A8 = lbl_8034AA88 / duration;
        } else {
            state->ratio_1A8 = lbl_8034AA8C;
            state->flag_19C = 1;
        }
    }
    return 1;
}
