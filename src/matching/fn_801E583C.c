typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Animation {
    u32 tag;
    u32 count;
} Animation;

typedef struct Resource {
    u32 words[3];
} Resource;

typedef struct RouteObjectDrawAnimatedContext {
    Resource *resources;
    void *value;
} RouteObjectDrawAnimatedContext;

typedef struct RouteObjectDrawAnimatedLeaf {
    s32 count;
    char pad_04[0x10];
    u32 flags_14;
} RouteObjectDrawAnimatedLeaf;

typedef struct RouteObjectDrawAnimatedLink {
    char pad_00[0x10];
    RouteObjectDrawAnimatedLeaf *leaf_10;
} RouteObjectDrawAnimatedLink;

typedef struct RouteObjectDrawAnimatedState {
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
    Animation *animation_0E8;
    void *secondary_0EC;
    char pad_0F0[0x10];
    RouteObjectDrawAnimatedContext *resource_100;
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
    s32 done_198;
    char pad_19C[0x2C];
    RouteObjectDrawAnimatedLink *link_1C8;
} RouteObjectDrawAnimatedState;

extern const f32 lbl_8034C000;
extern const f32 lbl_8034BFF0;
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
extern void route_object_push_draw_context(RouteObjectDrawAnimatedState *state);
extern void model_draw_with_staged_command(u16 field, u32 handle);
extern void draw_context_copy_current(RouteObjectDrawAnimatedContext *context);
extern void draw_context_push(RouteObjectDrawAnimatedContext *context);
extern s32 model_chunk_skip_ninja_header(u32 *handle);
extern void deferred_record_model(u32 handle, f32 *vector);
extern void draw_context_pop(s32 arg0);
extern void render_matrix_pop(void);

extern const f32 lbl_8034C004;
/* Same ABI as the model_draw_with_motions definition (kind, handle, frame, animation, secondary);
   this unit declares the float argument last, which sets the argument load order. */
extern void model_draw_with_motions(s32 kind, u32 handle, void *animation, void *secondary, f32 frame);

void route_object_draw_animated(RouteObjectDrawAnimatedState *state, s32 index, void *value, u32 end_adjust)
{
    RouteObjectDrawAnimatedLink *link;
    RouteObjectDrawAnimatedLeaf *leaf;

    if (state->handle_0E4 == 0) {
        return;
    }
    if (state->field_184 != 0 || lbl_8034C000 >= state->field_01C) {
        if (state->animation_0E8 != 0) {
            state->frame_18C += state->step_190;
            if (lbl_8034BFF0 > state->step_190) {
                if (lbl_8034BFF0 > state->frame_18C) {
                    state->done_198 = 1;
                    do {
                        state->frame_18C = (f32)state->animation_0E8->count + state->frame_18C;
                    } while (state->frame_18C < lbl_8034BFF0);
                }
            } else {
                if (state->frame_18C > (f32)state->animation_0E8->count - lbl_8034C004) {
                    state->done_198 = 1;
                    if (state->frame_18C >= (f32)state->animation_0E8->count) {
                        state->frame_18C = lbl_8034BFF0;
                    }
                }
            }
        } else {
            state->done_198 = 1;
        }
        return;
    }
    if (state->resource_100 != 0) {
        RouteObjectDrawAnimatedContext context;
        context.value = value;
        context.resources = state->resource_100->resources + index;
        render_texture_select_list(&context);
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

    render_matrix_scale(0, state->scale_050[0], state->scale_050[1], state->scale_050[2]);

    link = state->link_1C8;
    if (link != 0) {
        leaf = link->leaf_10;
        if (((leaf->count > 4 ? leaf->flags_14 : 0) & 1) != 0) {
            render_set_depth_test(1, 3, 0);
        }
    }

    if (state->animation_0E8 != 0) {
        if (state->frame_18C >= (f32)state->animation_0E8->count) {
            state->frame_18C = (f32)(state->animation_0E8->count - 1);
        } else if (state->frame_18C < lbl_8034BFF0) {
            state->frame_18C = lbl_8034BFF0;
        }
        model_draw_with_motions(state->field_176, state->handle_0E4, state->animation_0E8,
                    state->secondary_0EC, state->frame_18C);
        state->frame_18C += state->step_190;
        if (lbl_8034BFF0 > state->step_190) {
            if (lbl_8034BFF0 > state->frame_18C) {
                state->done_198 = 1;
                do {
                    state->frame_18C = (f32)state->animation_0E8->count + state->frame_18C;
                } while (state->frame_18C < lbl_8034BFF0);
            }
        } else {
            if (state->frame_18C > (f32)(state->animation_0E8->count - (end_adjust + 1))) {
                state->done_198 = 1;
                if (state->frame_18C >
                    (f32)state->animation_0E8->count - (state->step_190 + (f32)end_adjust)) {
                    state->frame_18C = state->frame_18C - (f32)state->animation_0E8->count;
                }
            }
        }
    } else {
        model_draw_with_staged_command(state->field_176, state->handle_0E4);
        state->done_198 = 1;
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
