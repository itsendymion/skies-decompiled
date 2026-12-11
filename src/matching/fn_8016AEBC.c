typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct SailingPanelSlideStepState {
    u8 pad_00;
    s8 done_01;
    s8 kind_02;
    u8 pad_03;
    f32 values_04[7];
    f32 target_20;
    u8 pad_24[0x0C];
    f32 current_30;
    f32 minimum_34;
    f32 threshold_38;
    f32 acceleration_3C;
    f32 limit_40;
    f32 velocity_44;
} SailingPanelSlideStepState;

typedef struct SailingPanelSlideStepNode {
    u8 pad_00[0x24];
    SailingPanelSlideStepState *state_24;
} SailingPanelSlideStepNode;

extern SailingPanelSlideStepNode *altitude_panel_node;

extern void interpolation_target_set_six(f32 x, f32 y, f32 *interpolation);
extern s32 interpolation_step_two_axis(f32 *interpolation);
extern void altitude_panel_draw(void);
extern f64 __fabs(f64 value);

s32 sailing_panel_slide_step(s32 result)
{
    SailingPanelSlideStepNode *node;
    SailingPanelSlideStepState *state;
    s8 direction;

    node = altitude_panel_node;
    state = node->state_24;
    switch (state->kind_02) {
    case 0:
        if (node != 0) {
            state->done_01 = 0;
        }
        if (altitude_panel_node != 0) {
            altitude_panel_node->state_24->values_04[0] = -60.0f;
            altitude_panel_node->state_24->values_04[1] = 0.0f;
        }
        if (altitude_panel_node != 0) {
            interpolation_target_set_six(0.0f, 0.0f, altitude_panel_node->state_24->values_04);
        }
        if (altitude_panel_node != 0) {
            altitude_panel_node->state_24->kind_02 = 6;
        }
        break;
    case 1:
        if (node != 0) {
            state->done_01 = 0;
        }
        if (altitude_panel_node != 0) {
            altitude_panel_node->state_24->values_04[0] = 0.0f;
            altitude_panel_node->state_24->values_04[1] = 0.0f;
        }
        if (altitude_panel_node != 0) {
            interpolation_target_set_six(-60.0f, 0.0f, altitude_panel_node->state_24->values_04);
        }
        if (altitude_panel_node != 0) {
            altitude_panel_node->state_24->kind_02 = 6;
        }
        break;
    case 6:
        if (node != 0) {
            result = interpolation_step_two_axis(state->values_04);
        }
        if (result == 1 && altitude_panel_node != 0) {
            altitude_panel_node->state_24->kind_02 = 10;
        }
        break;
    case 7:
        if (node != 0) {
            state->done_01 = 0;
        }
        if (altitude_panel_node != 0) {
            altitude_panel_node->state_24->values_04[0] = 0.0f;
            altitude_panel_node->state_24->values_04[1] = 0.0f;
        }
        if (altitude_panel_node != 0) {
            altitude_panel_node->state_24->kind_02 = 10;
        }
        break;
    case 8:
        if (node != 0) {
            state->done_01 = 1;
        }
        if (altitude_panel_node != 0) {
            altitude_panel_node->state_24->values_04[0] = 0.0f;
            altitude_panel_node->state_24->values_04[1] = 0.0f;
        }
        if (altitude_panel_node != 0) {
            altitude_panel_node->state_24->kind_02 = 10;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 9:
    case 10:
        break;
    }

    state = altitude_panel_node->state_24;
    if ((f32)__fabs(state->current_30 - state->target_20) <= state->threshold_38 &&
        (f32)__fabs(state->velocity_44) <= state->threshold_38) {
        state->current_30 = state->target_20;
    } else {
        if (state->acceleration_3C + (state->current_30 + state->velocity_44) > state->target_20) {
            direction = -1;
        } else {
            direction = 1;
        }
        state->acceleration_3C = state->threshold_38 * direction;
        state->velocity_44 += state->acceleration_3C;
        if ((f32)__fabs(state->velocity_44) > state->limit_40) {
            f32 limit = state->limit_40;

            state->velocity_44 = (state->velocity_44 > 0.0f) ? limit : -1.0f * limit;
        }
        state->current_30 += state->velocity_44;
        if (state->current_30 < state->minimum_34) {
            state->current_30 = state->minimum_34;
        }
    }
    if (altitude_panel_node->state_24->done_01 == 0) {
        altitude_panel_draw();
    }
    return 1;
}
