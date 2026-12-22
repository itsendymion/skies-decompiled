typedef float f32;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct NinjaTreeFindMarkerColourNode NinjaTreeFindMarkerColourNode;

typedef struct NinjaTreeFindMarkerColourOwner {
    u8 pad_00[0x4];
    void *field_04;
} NinjaTreeFindMarkerColourOwner;

typedef struct NinjaTreeFindMarkerColourRecord {
    s16 type;
    u8 pad_02[0x2];
    u32 field_04;
    u32 field_08;
    u32 field_0C;
} NinjaTreeFindMarkerColourRecord;

struct NinjaTreeFindMarkerColourNode {
    u32 flags;
    NinjaTreeFindMarkerColourOwner *field_04;
    f32 field_08;
    f32 field_0C;
    f32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    NinjaTreeFindMarkerColourNode *field_2C;
    NinjaTreeFindMarkerColourNode *field_30;
};

extern u32 pose_sample_channels;
extern s32 pose_sample_rest_only;
extern NinjaTreeFindMarkerColourNode *ninja_tree_found_node;
extern u8 ninja_tree_node_matrix[];
extern u8 ninja_tree_rotation_matrix[];
extern u8 marker_node_origin[];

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
extern NinjaTreeFindMarkerColourRecord *ninja_find_chunk_in_range(void *arg0, s32 arg1, s32 arg2);
extern void render_matrix_transform_point(void *arg0, void *arg1, u32 arg2);
extern void matrix_rotation_angles_zyx(void *arg0, u32 arg1);
extern void render_matrix_pop(void);
extern void render_matrix_copy_current_out(void *arg0);

#define SWAP_U32(value) \
    (((value) >> 24) | (((value) >> 8) & 0x0000FF00) | \
     (((value) << 8) & 0x00FF0000) | ((value) << 24))

/* Colour-keyed version of ninja_tree_find_nth: finds the hierarchy node whose owner
 * record (opcode 0x14..0x17) carries the 24-bit marker colour `arg2`
 * (0xFF0000/0xFF00/0xFF from actor_node_pose_sample) and outputs its world position and
 * rotation, including its first child's local transform. */
NinjaTreeFindMarkerColourNode *ninja_tree_find_marker_colour(NinjaTreeFindMarkerColourNode *arg0, void *arg1, u32 arg2, u32 *arg3) {
    f32 position[3];
    u32 words[3];
    f32 angles[3];
    NinjaTreeFindMarkerColourNode *child;
    NinjaTreeFindMarkerColourRecord *record;
    u32 color;

    if (arg0 != 0) {
        render_matrix_copy(0, ninja_tree_node_matrix);
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_copy(0, ninja_tree_rotation_matrix);
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();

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
                render_matrix_rotate_zyx(ninja_tree_rotation_matrix, words[0], words[1], words[2]);
            }

            if (pose_sample_channels & 4) {
                if (motion_sampler_scale_channel(angles, arg1) == 0) {
                    angles[0] = arg0->field_20;
                    angles[1] = arg0->field_24;
                    angles[2] = arg0->field_28;
                }
                render_matrix_scale(ninja_tree_node_matrix, angles[0], angles[1], angles[2]);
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

        if (arg0->field_04 != 0) {
            /* Colour words are stored little-endian; SWAP_U32 converts them. */
            record = ninja_find_chunk_in_range(arg0->field_04->field_04, 0x14, 0x17);
            if (record != 0) {
                color = 0;
                switch ((u8)record->type) {
                case 0x14:
                    color = SWAP_U32(record->field_04) & 0xFFFFFF;
                    break;
                case 0x15:
                case 0x16:
                    color = SWAP_U32(record->field_08) & 0xFFFFFF;
                    break;
                case 0x17:
                    color = SWAP_U32(record->field_0C) & 0xFFFFFF;
                    break;
                }

                if (color == arg2) {
                    ninja_tree_found_node = arg0;
                    child = arg0->field_2C;
                    if (child != 0) {
                        if (pose_sample_rest_only == 0) {
                            if (pose_sample_channels & 1) {
                                if (motion_sampler_position_channel(position, arg1) == 0) {
                                    position[0] = child->field_08;
                                    position[1] = child->field_0C;
                                    position[2] = child->field_10;
                                }
                                render_matrix_translate(ninja_tree_node_matrix, position[0], position[1], position[2]);
                            }

                            if (pose_sample_channels & 2) {
                                if (motion_sampler_rotation_channel(words, arg1) == 0) {
                                    words[0] = child->field_14;
                                    words[1] = child->field_18;
                                    words[2] = child->field_1C;
                                }
                                render_matrix_rotate_zyx(ninja_tree_node_matrix, words[0], words[1], words[2]);
                                render_matrix_rotate_zyx(ninja_tree_rotation_matrix, words[0], words[1], words[2]);
                            }

                            if (pose_sample_channels & 4) {
                                if (motion_sampler_scale_channel(angles, arg1) == 0) {
                                    angles[0] = child->field_20;
                                    angles[1] = child->field_24;
                                    angles[2] = child->field_28;
                                }
                                render_matrix_scale(ninja_tree_node_matrix, angles[0], angles[1], angles[2]);
                            }
                        } else {
                            if (!(child->flags & 1)) {
                                render_matrix_translate(ninja_tree_node_matrix, child->field_08, child->field_0C, child->field_10);
                            }
                            if (!(arg0->field_2C->flags & 2)) {
                                render_matrix_rotate_zyx(ninja_tree_node_matrix, child->field_14, child->field_18, child->field_1C);
                            }
                            if (!(arg0->field_2C->flags & 4)) {
                                render_matrix_scale(ninja_tree_node_matrix, child->field_20, child->field_24, child->field_28);
                            }
                            if (!(arg0->field_2C->flags & 2)) {
                                render_matrix_rotate_zyx(ninja_tree_rotation_matrix, child->field_14, child->field_18, child->field_1C);
                            }
                        }
                    }

                    render_matrix_transform_point(ninja_tree_node_matrix, marker_node_origin, arg3[0]);
                    matrix_rotation_angles_zyx(ninja_tree_rotation_matrix, arg3[1]);
                }
            }
        }

        if (ninja_tree_found_node == 0 && arg0->field_2C != 0) {
            ninja_tree_found_node = ninja_tree_find_marker_colour(arg0->field_2C, arg1, arg2, arg3);
        }

        render_matrix_pop();
        render_matrix_copy_current_out(ninja_tree_rotation_matrix);
        render_matrix_pop();
        render_matrix_copy_current_out(ninja_tree_node_matrix);

        if (ninja_tree_found_node == 0 && arg0->field_30 != 0) {
            ninja_tree_found_node = ninja_tree_find_marker_colour(arg0->field_30, arg1, arg2, arg3);
        }
    }

    return ninja_tree_found_node;
}
