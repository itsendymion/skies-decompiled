typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteObjectDrawThreeWaysContext {
    u32 words[10];
} RouteObjectDrawThreeWaysContext;

typedef struct RouteObjectDrawThreeWaysLeaf {
    s32 count;
    char pad_04[0x10];
    u32 flags_14;
} RouteObjectDrawThreeWaysLeaf;

typedef struct RouteObjectDrawThreeWaysLink {
    char pad_00[0x10];
    RouteObjectDrawThreeWaysLeaf *leaf_10;
} RouteObjectDrawThreeWaysLink;

typedef struct RouteObjectDrawThreeWaysState {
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
    u32 handle_0E4;
    char pad_0E8[0x18];
    void *resource_100;
    char pad_104[0x68];
    s16 field_16C;
    s16 field_16E;
    char pad_170[6];
    u16 field_176;
    char pad_178[0x0C];
    s32 field_184;
    char pad_188[0x40];
    RouteObjectDrawThreeWaysLink *link_1C8;
} RouteObjectDrawThreeWaysState;

extern f32 lbl_8034C000;
extern f32 lbl_8034BFF0;
extern s32 route_fog_draw_unlit;
extern s32 actor_draw_state;
extern s32 model_draw_current_handle;

extern void render_texture_select_list(void *resource);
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
extern void render_set_depth_test(s32 arg0, s32 arg1, s32 arg2);
extern void route_object_push_draw_context(RouteObjectDrawThreeWaysState *state);
extern void model_draw_with_staged_command(u16 field, u32 handle);
extern void draw_context_copy_current(RouteObjectDrawThreeWaysContext *context);
extern void draw_context_push(RouteObjectDrawThreeWaysContext *context);
extern s32 model_chunk_skip_ninja_header(u32 *handle);
extern void deferred_record_model(u32 handle, f32 *vector);
extern void draw_context_pop(s32 arg0);
extern void render_matrix_pop(void);

void route_object_draw_three_ways(s32 mode, RouteObjectDrawThreeWaysState *state) {
    if (state->handle_0E4 == 0) {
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
    {
        RouteObjectDrawThreeWaysLink *link;
        RouteObjectDrawThreeWaysLeaf *leaf;

        if (state->resource_100 != 0) {
            render_texture_select_list(state->resource_100);
        }
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();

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

        render_matrix_scale(0, state->scale_050[0], state->scale_050[1], state->scale_050[2]);

        link = state->link_1C8;
        if (link != 0) {
            leaf = link->leaf_10;
            if (((leaf->count > 4 ? leaf->flags_14 : 0) & 1) != 0) {
                render_set_depth_test(1, 3, 0);
            }
        }

        if (mode == 0) {
            route_object_push_draw_context(state);
            model_draw_with_staged_command(state->field_176, state->handle_0E4);
        } else if (mode == 1) {
            RouteObjectDrawThreeWaysContext context;
            u32 handle;
            f32 vector[4];

            draw_context_copy_current(&context);
            if (route_fog_draw_unlit != 0) {
                context.words[0] |= 0x2000;
            }
            draw_context_push(&context);
            handle = state->handle_0E4;
            if (model_chunk_skip_ninja_header(&handle) != 0) {
                model_draw_current_handle = handle;
                vector[0] = lbl_8034BFF0;
                vector[1] = lbl_8034BFF0;
                vector[2] = lbl_8034BFF0;
                vector[3] = lbl_8034BFF0;
                deferred_record_model(handle, vector);
            }
        } else if (mode == 2) {
            u32 handle;
            f32 vector[4];

            route_object_push_draw_context(state);
            handle = state->handle_0E4;
            if (model_chunk_skip_ninja_header(&handle) != 0) {
                actor_draw_state = -1;
                model_draw_current_handle = handle;
                vector[0] = lbl_8034BFF0;
                vector[1] = lbl_8034BFF0;
                vector[2] = lbl_8034BFF0;
                vector[3] = lbl_8034BFF0;
                deferred_record_model(handle, vector);
            }
        }

        link = state->link_1C8;
        if (link != 0) {
            leaf = link->leaf_10;
            if (((leaf->count > 4 ? leaf->flags_14 : 0) & 1) != 0) {
                render_set_depth_test(1, 3, 1);
            }
        }

        draw_context_pop(0);
        render_matrix_pop();
    }
}
