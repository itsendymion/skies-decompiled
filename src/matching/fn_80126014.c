typedef unsigned char u8;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;

typedef struct Fn80126014State {
    u8 pad_00[0x10];
    s16 mode_10;
    u8 pad_12[2];
    s16 active_14;
    u8 pad_16[0x0A];
    s16 enabled_20;
} Fn80126014State;

typedef struct Fn80126014Output {
    u8 pad_00[0x12];
    s8 active_12;
    s8 code_13;
    s8 active_14;
    s8 code_15;
    u8 pad_16[1];
    s8 index_17;
    u8 pad_18[0x0C];
    u32 flags_24;
    u8 pad_28[0xF0];
    s8 table_118[1];
} Fn80126014Output;

extern void ship_record_update_from_input(Fn80126014State *state);
extern void ship_selector_raise_hit_cues(Fn80126014State *state, Fn80126014Output *output);
extern void ship_animation_transition_step(void *object, Fn80126014Output *output);
extern void ship_animation_transition_handoff(void *object, Fn80126014Output *output);
extern void ship_selector_step_motion_sequence(void *object, Fn80126014Output *output);

void ship_selector_dispatch_updates(void *object,
                 Fn80126014State *state,
                 Fn80126014Output *output) {
    ship_record_update_from_input(state);

    if (output->flags_24 & 1) {
        ship_selector_raise_hit_cues(state, output);
        ship_animation_transition_step(object, output);
    }

    if (output->flags_24 & 4) {
        if (state->active_14 != 0 && state->mode_10 == 2) {
            output->active_14 = 1;
            output->code_15 = 0;
        }
        ship_animation_transition_handoff(object, output);
    }

    if (output->flags_24 & 2) {
        if (state->enabled_20 != 0) {
            if (output->table_118[output->index_17] == -1) {
                output->code_13 = 0;
            } else {
                output->code_13 = output->index_17;
            }
            output->active_12 = 1;
        }
        ship_selector_step_motion_sequence(object, output);
    }
}
