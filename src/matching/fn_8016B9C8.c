typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct CameraAnglePanelStepState {
    u8 pad_00;
    s8 done_01;
    s8 kind_02;
    s8 next_03;
    f32 values_04[7];
    s32 target_20;
    s32 current_24;
    s32 threshold_28;
    s32 acceleration_2C;
    s32 limit_30;
    s32 velocity_34;
    s32 target_38;
    s32 current_3C;
    s32 threshold_40;
    s32 acceleration_44;
    s32 limit_48;
    s32 velocity_4C;
} CameraAnglePanelStepState;

typedef struct CameraAnglePanelStepNode {
    u8 pad_00[0x24];
    CameraAnglePanelStepState *state_24;
} CameraAnglePanelStepNode;

extern CameraAnglePanelStepNode *camera_angle_panel_node;
extern s32 camera_angle_panel_spin_angle;
extern s32 camera_angle_panel_spin_step;

extern void interpolation_target_set_six(f32 x, f32 y, f32 *interpolation);
extern s32 interpolation_step_two_axis(f32 *interpolation);
extern void camera_angle_panel_display(void);
extern f64 __fabs(f64 value);

static inline void set_current(CameraAnglePanelStepNode *node, s32 value)
{
    if (node != 0) {
        node->state_24->current_24 = value;
    }
}

static inline void set_target(CameraAnglePanelStepNode *node, s32 value)
{
    if (node != 0) {
        node->state_24->target_20 = value;
    }
}

s32 camera_angle_panel_step(void)
{
    CameraAnglePanelStepNode *node;
    CameraAnglePanelStepState *state;
    s32 result;
    s8 direction;

    node = camera_angle_panel_node;
    state = node->state_24;
    switch (state->kind_02) {
    case 2:
        if (node != 0) {
            state->done_01 = 0;
        }
        if (camera_angle_panel_node != 0) {
            camera_angle_panel_node->state_24->values_04[0] = 250.0f;
            camera_angle_panel_node->state_24->values_04[1] = 0.0f;
        }
        if (camera_angle_panel_node != 0) {
            interpolation_target_set_six(0.0f, 0.0f, camera_angle_panel_node->state_24->values_04);
        }
        if (camera_angle_panel_node != 0) {
            camera_angle_panel_node->state_24->kind_02 = 6;
        }
        break;
    case 3:
        if (node != 0) {
            state->done_01 = 0;
        }
        if (camera_angle_panel_node != 0) {
            camera_angle_panel_node->state_24->values_04[0] = 0.0f;
            camera_angle_panel_node->state_24->values_04[1] = 0.0f;
        }
        if (camera_angle_panel_node != 0) {
            interpolation_target_set_six(250.0f, 0.0f, camera_angle_panel_node->state_24->values_04);
        }
        if (camera_angle_panel_node != 0) {
            camera_angle_panel_node->state_24->kind_02 = 6;
        }
        break;
    case 6:
        result = interpolation_step_two_axis(state->values_04);
        if (result == 1 && camera_angle_panel_node != 0) {
            camera_angle_panel_node->state_24->kind_02 = 10;
        }
        break;
    case 7:
        if (node != 0) {
            state->done_01 = 0;
        }
        if (camera_angle_panel_node != 0) {
            camera_angle_panel_node->state_24->values_04[0] = 0.0f;
            camera_angle_panel_node->state_24->values_04[1] = 0.0f;
        }
        if (camera_angle_panel_node != 0) {
            camera_angle_panel_node->state_24->kind_02 = 10;
        }
        break;
    case 8:
        if (node != 0) {
            state->done_01 = 1;
        }
        if (camera_angle_panel_node != 0) {
            camera_angle_panel_node->state_24->values_04[0] = 0.0f;
            camera_angle_panel_node->state_24->values_04[1] = 0.0f;
        }
        if (camera_angle_panel_node != 0) {
            camera_angle_panel_node->state_24->kind_02 = 10;
        }
        break;
    case 9:
        camera_angle_panel_spin_angle += camera_angle_panel_spin_step;
        if (camera_angle_panel_spin_angle > 0xFFFF) {
            camera_angle_panel_spin_angle -= 0xFFFF;
        }
        set_current(node, camera_angle_panel_spin_angle);
        set_target(camera_angle_panel_node, camera_angle_panel_spin_angle);
        break;
    case 10:
        if (state->next_03 != 10) {
            state->kind_02 = state->next_03;
            camera_angle_panel_node->state_24->next_03 = 10;
        }
        break;
    case 0:
    case 1:
    case 4:
    case 5:
        break;
    }

    state = camera_angle_panel_node->state_24;
    if ((f32)__fabs((f32)(state->current_24 - state->target_20)) <= (f32)state->threshold_28 &&
        (f32)__fabs((f32)state->velocity_34) <= (f32)state->threshold_28) {
        state->current_24 = state->target_20;
    } else {
        if (state->acceleration_2C + (state->current_24 + state->velocity_34) > state->target_20) {
            direction = -1;
        } else {
            direction = 1;
        }
        state->acceleration_2C = state->threshold_28 * direction;
        state->velocity_34 += state->acceleration_2C;
        if ((f32)__fabs((f32)state->velocity_34) > (f32)state->limit_30) {
            s32 limit = state->limit_30;

            state->velocity_34 = (state->velocity_34 > 0) ? limit : -limit;
        }
        state->current_24 += state->velocity_34;
    }

    state = camera_angle_panel_node->state_24;
    if ((f32)__fabs((f32)(state->current_3C - state->target_38)) <= (f32)state->threshold_40 &&
        (f32)__fabs((f32)state->velocity_4C) <= (f32)state->threshold_40) {
        state->current_3C = state->target_38;
    } else {
        if (state->acceleration_44 + (state->current_3C + state->velocity_4C) > state->target_38) {
            direction = -1;
        } else {
            direction = 1;
        }
        state->acceleration_44 = state->threshold_40 * direction;
        state->velocity_4C += state->acceleration_44;
        if ((f32)__fabs((f32)state->velocity_4C) > (f32)state->limit_48) {
            s32 limit = state->limit_48;

            state->velocity_4C = (state->velocity_4C > 0) ? limit : -limit;
        }
        state->current_3C += state->velocity_4C;
        if ((f32)__fabs((f32)(state->target_38 - state->current_3C)) > 65535.0f) {
            state->current_3C += direction * 0xFFFF;
        }
    }
    if (camera_angle_panel_node->state_24->done_01 == 0) {
        camera_angle_panel_display();
    }
    return 1;
}
