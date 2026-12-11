typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct NinjaTreeDrawStagedNode {
    char pad_00[4];
    u32 handle_04;
    f32 position_08[3];
    s32 rotation_14[3];
    f32 scale_20[3];
    struct NinjaTreeDrawStagedNode *child_2C;
    struct NinjaTreeDrawStagedNode *child_30;
} NinjaTreeDrawStagedNode;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(s32 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(s32 matrix, f32 x, f32 y, f32 z);
extern void camera_face_matrix_all(s32 matrix, s32 x, s32 y, s32 z);
extern void render_command_run_00000008(u32 handle, u32 selector);
extern void render_command_run_00000004(u32 handle, u32 selector);
extern void render_command_run_00000002(u32 handle, u32 selector);
extern void render_command_run_00000001(u32 handle, u32 selector);
extern void render_matrix_pop(void);

/* Traverses the render-node tree and dispatches each node's resource. */
void ninja_tree_draw_staged(s32 x, s32 y, s32 z, s32 selector,
                 NinjaTreeDrawStagedNode *node) {
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_translate(0, node->position_08[0], node->position_08[1],
                node->position_08[2]);

    if (node->handle_04 != 0) {
        render_matrix_rotate_zyx(0, node->rotation_14[0], node->rotation_14[1],
                    node->rotation_14[2]);
        x += node->rotation_14[0];
        y += node->rotation_14[1];
        z += node->rotation_14[2];
    }

    render_matrix_scale(0, node->scale_20[0], node->scale_20[1], node->scale_20[2]);

    if (node->handle_04 != 0) {
        s32 dispatch;
        u32 handle;

        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        camera_face_matrix_all(0, -x, -y, -z);

        dispatch = selector;
        handle = node->handle_04;
        if (dispatch < 0) {
            dispatch = -dispatch;
        }
        switch (dispatch & 0x7F) {
        case 0:
            render_command_run_00000002(handle, dispatch);
            break;
        case 1:
            render_command_run_00000001(handle, dispatch);
            break;
        case 2:
            render_command_run_00000008(handle, dispatch);
            break;
        case 3:
            render_command_run_00000004(handle, dispatch);
            break;
        }
        render_matrix_pop();
    }

    if (node->child_2C != 0) {
        ninja_tree_draw_staged(x, y, z, selector, node->child_2C);
    }

    if (node->handle_04 != 0) {
        x -= node->rotation_14[0];
        y -= node->rotation_14[1];
        z -= node->rotation_14[2];
    }

    render_matrix_pop();

    if (node->child_30 != 0) {
        ninja_tree_draw_staged(x, y, z, selector, node->child_30);
    }
}
