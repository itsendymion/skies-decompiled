typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteObjectDrawScrollSlotMotionRouteAnimState {
    s16 value_00;
    s16 count_02;
    int *table_04;
} RouteObjectDrawScrollSlotMotionRouteAnimState;

typedef struct RouteObjectDrawScrollSlotMotionRouteRenderState {
    char pad_000[0x1C];
    f32 field_01C;
    char pad_020[0x18];
    f32 position_038[3];
    s32 rotation_044[3];
    f32 scale_050[3];
    char pad_05C[0x58];
    f32 position_0B4[3];
    s32 rotation_0C0[3];
    char pad_0CC[0x1C];
    void *field_0E8;
    char pad_0EC[0x80];
    s16 field_16C;
    s16 field_16E;
    char pad_170[6];
    u16 field_176;
    char pad_178[0x0C];
    s32 field_184;
    char pad_188[4];
    f32 frame_18C;
    f32 step_190;
    char pad_194[4];
    s32 field_198;
    char pad_19C[0x10];
    void *field_1AC;
    RouteObjectDrawScrollSlotMotionRouteAnimState *anim_1B0;
} RouteObjectDrawScrollSlotMotionRouteRenderState;

extern void route_object_push_draw_context(RouteObjectDrawScrollSlotMotionRouteRenderState *state);
extern f32 lbl_8034C000;
extern void texture_slot_draw_model_with_motion(u16 field_176, void *field_1AC, s16 value,
                        void *field_0E8, f32 frame);
extern void texture_slot_draw_model(u16 field_176, void *field_1AC, s16 value);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_scale(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_face_matrix_all(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_face_matrix_x(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_face_matrix_y(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_face_matrix_z(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_rotate_matrix_with_angles(s32 matrix, s32 x, s32 y, s32 z);
extern void draw_context_pop(s32 arg0);
extern void render_matrix_pop(void);

void route_object_draw_scroll_slot_motion(RouteObjectDrawScrollSlotMotionRouteRenderState *state) {
    if (state->field_1AC == 0) {
        return;
    }
    if (state->field_01C <= lbl_8034C000) {
        return;
    }
    switch (state->field_184) {
    case 0:
        break;
    default:
        return;
    }

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    route_object_push_draw_context(state);

    if (state->field_16C == 0) {
        s32 x;
        s32 y;
        s32 z;

        render_matrix_translate(0, state->position_038[0], state->position_038[1],
                    state->position_038[2]);
        z = state->rotation_044[2];
        y = state->rotation_044[1];
        x = state->rotation_044[0];
        switch (state->field_16E) {
        case 0:
            render_matrix_rotate_yxz(0, x, y, z);
            break;
        case 1:
            x = 0;
            y = 0;
            z = 0;
            camera_face_matrix_all(0, x, y, z);
            break;
        case 2:
            x = 0;
            camera_face_matrix_x(0, x, y, z);
            break;
        case 3:
            y = 0;
            camera_face_matrix_y(0, x, y, z);
            break;
        case 4:
            z = 0;
            camera_face_matrix_z(0, x, y, z);
            break;
        case 5:
            x = 0;
            y = 0;
            camera_rotate_matrix_with_angles(0, x, y, z);
            break;
        }
    } else {
        render_matrix_translate(0, state->position_038[0], state->position_038[1],
                    state->position_038[2]);
        render_matrix_rotate_yxz(0, state->rotation_044[0], state->rotation_044[1],
                    state->rotation_044[2]);
        render_matrix_translate(0, state->position_0B4[0], state->position_0B4[1],
                    state->position_0B4[2]);
        switch (state->field_16E) {
        case 0:
            render_matrix_rotate_yxz(0, state->rotation_0C0[0], state->rotation_0C0[1],
                        state->rotation_0C0[2]);
            break;
        case 1:
            camera_face_matrix_all(0, -state->rotation_044[0], -state->rotation_044[1],
                        -state->rotation_044[2]);
            break;
        case 2:
            camera_face_matrix_x(0, -state->rotation_044[0], state->rotation_0C0[1],
                        state->rotation_0C0[2]);
            break;
        case 3:
            camera_face_matrix_y(0, state->rotation_0C0[0], -state->rotation_044[1],
                        state->rotation_0C0[2]);
            break;
        case 4:
            camera_face_matrix_z(0, state->rotation_0C0[0], state->rotation_0C0[1],
                        -state->rotation_044[2]);
            break;
        case 5:
            camera_rotate_matrix_with_angles(0, -state->rotation_044[0], -state->rotation_044[1],
                        state->rotation_0C0[2]);
            break;
        }
    }

    render_matrix_scale(0, state->scale_050[0], state->scale_050[1],
                state->scale_050[2]);

    if (state->field_0E8 != 0) {
        RouteObjectDrawScrollSlotMotionRouteAnimState *anim = state->anim_1B0;
        if (anim != 0) {
            texture_slot_draw_model_with_motion(state->field_176, state->field_1AC, anim->value_00,
                        state->field_0E8, state->frame_18C);
        } else {
            texture_slot_draw_model_with_motion(state->field_176, state->field_1AC, 0,
                        state->field_0E8, state->frame_18C);
        }
    } else {
        RouteObjectDrawScrollSlotMotionRouteAnimState *anim = state->anim_1B0;
        if (anim != 0) {
            texture_slot_draw_model(state->field_176, state->field_1AC, anim->value_00);
        } else {
            texture_slot_draw_model(state->field_176, state->field_1AC, 0);
        }
    }

    draw_context_pop(0);
    render_matrix_pop();
}
