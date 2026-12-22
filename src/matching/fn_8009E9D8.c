typedef float f32;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct NinjaTreeFindNthNode NinjaTreeFindNthNode;

struct NinjaTreeFindNthNode {
    u32 flags;
    u8 pad_04[0x4];
    f32 field_08;
    f32 field_0C;
    f32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    NinjaTreeFindNthNode *field_2C;
    NinjaTreeFindNthNode *field_30;
};

extern u32 pose_sample_channels;
extern u32 ninja_tree_node_counter;
extern s32 pose_sample_rest_only;
extern NinjaTreeFindNthNode *ninja_tree_found_node;
extern u8 ninja_tree_node_matrix[];
extern u8 ninja_tree_rotation_matrix[];
extern u8 found_node_origin[];

extern void render_matrix_copy(s32 arg0, void *arg1);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern int motion_sampler_position_channel(f32 *arg0, void *arg1);
extern int motion_sampler_rotation_channel(u32 *arg0, void *arg1);
extern int motion_sampler_scale_channel(f32 *arg0, void *arg1);
extern void render_matrix_translate(void *arg0, f32 arg1, f32 arg2, f32 arg3);
extern void render_matrix_rotate_zyx(void *arg0, u32 arg1, u32 arg2, u32 arg3);
extern void render_matrix_scale(void *arg0, f32 arg1, f32 arg2, f32 arg3);
extern void motion_sampler_next_node(void);
extern void render_matrix_transform_point(void *arg0, void *arg1, u32 arg2);
extern void matrix_rotation_angles_zyx(void *arg0, u32 arg1);
extern void render_matrix_pop(void);
extern void render_matrix_copy_current_out(void *arg0);

/* Pre-order walk of a node hierarchy (first child +0x2C, next sibling +0x30)
 * that accumulates each node's transform in ninja_tree_node_matrix (full) and
 * ninja_tree_rotation_matrix (rotation only). The node whose pre-order number
 * (ninja_tree_node_counter) equals `arg2` is recorded with its world position and
 * rotation in arg3[0]/arg3[1]. */
NinjaTreeFindNthNode *ninja_tree_find_nth(NinjaTreeFindNthNode *arg0, void *arg1, u32 arg2, u32 *arg3) {
    f32 position[3];
    f32 angles[3];
    u32 words[3];

    if (arg0 != 0) {
        /* Load each parent matrix as current and push it, so it can be restored
         * after the children are visited. */
        render_matrix_copy(0, ninja_tree_node_matrix);
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_copy(0, ninja_tree_rotation_matrix);
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();

        /* Animated: sample the tracks (mode bits in pose_sample_channels), falling back to
         * the node's rest values; static: apply rest values unless node flags
         * 1/2/4 suppress them. */
        if (pose_sample_rest_only == 0) {
            if (pose_sample_channels & 1) {
                if (motion_sampler_position_channel(position, arg1) == 0) {
                    position[0] = arg0->field_08;
                    position[1] = arg0->field_0C;
                    position[2] = arg0->field_10;
                }
                render_matrix_translate(ninja_tree_node_matrix, position[0], position[1], position[2]);
            }

            if (pose_sample_channels & 2) {
                if (motion_sampler_rotation_channel(words, arg1) == 0) {
                    words[0] = arg0->field_14;
                    words[1] = arg0->field_18;
                    words[2] = arg0->field_1C;
                }
                render_matrix_rotate_zyx(ninja_tree_node_matrix, words[0], words[1], words[2]);
            }

            if (pose_sample_channels & 4) {
                if (motion_sampler_scale_channel(angles, arg1) == 0) {
                    angles[0] = arg0->field_20;
                    angles[1] = arg0->field_24;
                    angles[2] = arg0->field_28;
                }
                render_matrix_scale(ninja_tree_node_matrix, angles[0], angles[1], angles[2]);
            }

            if (pose_sample_channels & 2) {
                if (motion_sampler_rotation_channel(words, arg1) == 0) {
                    words[0] = arg0->field_14;
                    words[1] = arg0->field_18;
                    words[2] = arg0->field_1C;
                }
                render_matrix_rotate_zyx(ninja_tree_rotation_matrix, words[0], words[1], words[2]);
            }
            motion_sampler_next_node();
        } else {
            if (!(arg0->flags & 1)) {
                render_matrix_translate(ninja_tree_node_matrix, arg0->field_08, arg0->field_0C, arg0->field_10);
            }
            if (!(arg0->flags & 2)) {
                render_matrix_rotate_zyx(ninja_tree_node_matrix, arg0->field_14, arg0->field_18, arg0->field_1C);
            }
            if (!(arg0->flags & 4)) {
                render_matrix_scale(ninja_tree_node_matrix, arg0->field_20, arg0->field_24, arg0->field_28);
            }
            if (!(arg0->flags & 2)) {
                render_matrix_rotate_zyx(ninja_tree_rotation_matrix, arg0->field_14, arg0->field_18, arg0->field_1C);
            }
        }

        if (ninja_tree_node_counter == arg2) {
            ninja_tree_found_node = arg0;
            render_matrix_transform_point(ninja_tree_node_matrix, found_node_origin, arg3[0]);
            matrix_rotation_angles_zyx(ninja_tree_rotation_matrix, arg3[1]);
        }

        ninja_tree_node_counter++;
        if (ninja_tree_found_node == 0 && arg0->field_2C != 0) {
            ninja_tree_found_node = ninja_tree_find_nth(arg0->field_2C, arg1, arg2, arg3);
        }

        /* Pop and restore both parent matrices before visiting the next sibling. */
        render_matrix_pop();
        render_matrix_copy_current_out(ninja_tree_rotation_matrix);
        render_matrix_pop();
        render_matrix_copy_current_out(ninja_tree_node_matrix);

        if (ninja_tree_found_node == 0 && arg0->field_30 != 0) {
            ninja_tree_found_node = ninja_tree_find_nth(arg0->field_30, arg1, arg2, arg3);
        }
    }

    return ninja_tree_found_node;
}
