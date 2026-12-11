typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Animation {
    u32 tag;
    u32 count;
} Animation;

typedef struct Context {
    u32 tag;
    void *value;
} Context;

typedef struct BlendValues {
    Animation *previous;
    Animation *current;
    f32 previous_frame;
    f32 current_frame;
} BlendValues;

typedef struct RouteObjectDrawBlendedRouteRenderState {
    char pad_000[0x1C];
    f32 field_01C;
    char pad_020[0x18];
    f32 position_038[3];
    s32 rotation_044[3];
    f32 scale_050[3];
    char pad_05C[0x58];
    f32 position_0B4[3];
    s32 rotation_0C0[3];
    char pad_0CC[0x18];
    void *model_0E4;
    Animation *field_0E8;
    Animation *secondary_0EC;
    Animation *previous_0F0;
    Animation *previous_secondary_0F4;
    char pad_0F8[8];
    Context *context_100;
    char pad_104[0x68];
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
    s32 done_19C;
    f32 previous_frame_1A0;
    f32 blend_1A4;
    f32 blend_step_1A8;
} RouteObjectDrawBlendedRouteRenderState;

extern void route_object_push_draw_context(RouteObjectDrawBlendedRouteRenderState *state);
extern const f32 lbl_8034C000;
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

extern const f32 lbl_8034BFF0;
extern const f32 lbl_8034C004;
extern const f32 lbl_8034C008;
extern void route_object_draw_animated_model(RouteObjectDrawBlendedRouteRenderState *state, s32 flag, void *value);
extern void render_texture_select_list(Context *context);
extern void model_chunk_skip_known_header(void *model);
extern void model_draw_with_staged_command(u32 kind, void *model);
extern void model_draw_blended_motions(u32 kind, void *model, f32 blend, BlendValues *values, BlendValues *secondary);

void route_object_draw_blended(RouteObjectDrawBlendedRouteRenderState *state)
{
    if (state->model_0E4 == 0) {
        return;
    }
    if (state->previous_0F0 == 0) {
        void *value;
        if (state->context_100 != 0) {
            value = state->context_100->value;
        } else {
            value = 0;
        }
        route_object_draw_animated_model(state, 0, value);
        return;
    }
    if (state->field_184 != 0 || lbl_8034C000 >= state->field_01C) {
        if (state->field_0E8 != 0) {
            f32 blend = state->blend_1A4 + state->blend_step_1A8;


            state->blend_1A4 = blend;
            if (blend > lbl_8034C004 - state->blend_step_1A8) {
                state->done_19C = 1;
                state->blend_1A4 = lbl_8034BFF0;
            }
        } else {
            state->done_19C = 1;
        }
        return;
    }
    if (state->context_100 != 0) {
        render_texture_select_list(state->context_100);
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
        BlendValues values;
        f32 blend;

        model_chunk_skip_known_header(state->model_0E4);
        values.previous = state->previous_0F0;
        values.current = state->field_0E8;
        values.previous_frame = state->previous_frame_1A0;
        values.current_frame = state->frame_18C;
        if (values.previous_frame >= (f32)values.previous->count) {
            values.previous_frame = (f32)(values.previous->count - 1);
        } else if (values.previous_frame < lbl_8034BFF0) {
            values.previous_frame = lbl_8034BFF0;
        }
        if (values.current_frame >= (f32)state->field_0E8->count) {
            values.current_frame = (f32)(state->field_0E8->count - 1);
        } else if (values.current_frame < lbl_8034BFF0) {
            values.current_frame = lbl_8034BFF0;
        }
        if (state->blend_1A4 >= lbl_8034C004) {
            state->blend_1A4 = lbl_8034C008;
        } else if (state->blend_1A4 < lbl_8034BFF0) {
            state->blend_1A4 = lbl_8034BFF0;
        }
        if (state->secondary_0EC != 0) {
            BlendValues secondary;
            secondary.previous = state->previous_secondary_0F4;
            secondary.current = state->secondary_0EC;
            secondary.previous_frame = values.previous_frame;
            secondary.current_frame = values.current_frame;
            model_draw_blended_motions(state->field_176, state->model_0E4, state->blend_1A4, &values, &secondary);
        } else {
            model_draw_blended_motions(state->field_176, state->model_0E4, state->blend_1A4, &values, 0);
        }
        blend = state->blend_1A4 + state->blend_step_1A8;
        state->blend_1A4 = blend;
        if (blend >= lbl_8034C004) {
            state->done_19C = 1;
            state->blend_1A4 = lbl_8034BFF0;
        }
    } else {
        model_draw_with_staged_command(state->field_176, state->model_0E4);
        state->done_19C = 1;
    }
    draw_context_pop(0);
    render_matrix_pop();
}
