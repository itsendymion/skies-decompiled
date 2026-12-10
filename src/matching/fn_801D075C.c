typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern s32 scene_render_flags;
extern s32 staged_command;
extern void *staged_chunk_model;
extern void *staged_object_tree;
extern void *staged_motion;
extern void *staged_shape_motion;
extern void *staged_motion_link;
extern void *staged_link_shape_motion;
extern f32 staged_scalar;

extern void chunk_draw_model_two_sided(void *arg0);
extern void chunk_cpu_draw_model_plain(void *arg0);
extern void chunk_cpu_draw_model_lit_bank1(void *arg0);
extern void chunk_cpu_draw_model_effect(void *arg0);
extern void chunk_cpu_draw_model_lit_bank2(void *arg0);
extern void chunk_cpu_draw_tree_plain(void *arg0);
extern void chunk_cpu_draw_tree_lit_bank1(void *arg0);
extern void chunk_cpu_draw_tree_effect(void *arg0);
extern void chunk_cpu_draw_tree_lit_bank2(void *arg0);
extern void motion_draw_tree(void *arg0, void *arg1, f32 value);
extern void motion_draw_tree_set2(void *arg0, void *arg1, f32 value);
extern void motion_draw_tree_set3(void *arg0, void *arg1, f32 value);
extern void motion_draw_tree_set4(void *arg0, void *arg1, f32 value);
extern void motion_draw_tree_linked(void *arg0, void *arg1, f32 value);
extern void motion_draw_tree_linked_set2(void *arg0, void *arg1, f32 value);
extern void motion_draw_tree_linked_set3(void *arg0, void *arg1, f32 value);
extern void motion_draw_tree_linked_set4(void *arg0, void *arg1, f32 value);
extern void command_setup_9338_with_890a4(void *arg0, void *arg1, void *arg2, f32 value);
extern void command_setup_9338_with_873bc(void *arg0, void *arg1, void *arg2, f32 value);
extern void command_setup_9338_with_87c14(void *arg0, void *arg1, void *arg2, f32 value);
extern void command_setup_9338_with_8ab48(void *arg0, void *arg1, void *arg2, f32 value);
extern void command_setup_9b94_with_890a4(void *arg0, void *arg1, void *arg2, f32 value);
extern void command_setup_9b94_with_873bc(void *arg0, void *arg1, void *arg2, f32 value);
extern void command_setup_9b94_with_87c14(void *arg0, void *arg1, void *arg2, f32 value);
extern void command_setup_9b94_with_8ab48(void *arg0, void *arg1, void *arg2, f32 value);

void render_command_draw_staged(void) {
    if ((scene_render_flags & 0x400000) != 0 && staged_command == 0x10) {
        chunk_draw_model_two_sided(staged_object_tree);
    } else {
        switch (staged_command) {
        case 1:
            chunk_cpu_draw_model_plain(staged_chunk_model);
            break;
        case 2:
            chunk_cpu_draw_model_lit_bank1(staged_chunk_model);
            break;
        case 4:
            chunk_cpu_draw_model_effect(staged_chunk_model);
            break;
        case 8:
            chunk_cpu_draw_model_lit_bank2(staged_chunk_model);
            break;
        case 0x10:
            chunk_cpu_draw_tree_plain(staged_object_tree);
            break;
        case 0x20:
            chunk_cpu_draw_tree_lit_bank1(staged_object_tree);
            break;
        case 0x40:
            chunk_cpu_draw_tree_effect(staged_object_tree);
            break;
        case 0x80:
            chunk_cpu_draw_tree_lit_bank2(staged_object_tree);
            break;
        case 0x1000:
            motion_draw_tree(staged_object_tree, staged_motion, staged_scalar);
            break;
        case 0x2000:
            motion_draw_tree_set2(staged_object_tree, staged_motion, staged_scalar);
            break;
        case 0x4000:
            motion_draw_tree_set3(staged_object_tree, staged_motion, staged_scalar);
            break;
        case 0x8000:
            motion_draw_tree_set4(staged_object_tree, staged_motion, staged_scalar);
            break;
        case 0x10000:
            command_setup_9338_with_890a4(staged_object_tree, staged_motion, staged_shape_motion, staged_scalar);
            break;
        case 0x20000:
            command_setup_9338_with_873bc(staged_object_tree, staged_motion, staged_shape_motion, staged_scalar);
            break;
        case 0x40000:
            command_setup_9338_with_87c14(staged_object_tree, staged_motion, staged_shape_motion, staged_scalar);
            break;
        case 0x80000:
            command_setup_9338_with_8ab48(staged_object_tree, staged_motion, staged_shape_motion, staged_scalar);
            break;
        case 0x100000:
            motion_draw_tree_linked(staged_object_tree, staged_motion_link, staged_scalar);
            break;
        case 0x200000:
            motion_draw_tree_linked_set2(staged_object_tree, staged_motion_link, staged_scalar);
            break;
        case 0x400000:
            motion_draw_tree_linked_set3(staged_object_tree, staged_motion_link, staged_scalar);
            break;
        case 0x800000:
            motion_draw_tree_linked_set4(staged_object_tree, staged_motion_link, staged_scalar);
            break;
        case 0x1000000:
            command_setup_9b94_with_890a4(staged_object_tree, staged_motion_link, staged_link_shape_motion, staged_scalar);
            break;
        case 0x2000000:
            command_setup_9b94_with_873bc(staged_object_tree, staged_motion_link, staged_link_shape_motion, staged_scalar);
            break;
        case 0x4000000:
            command_setup_9b94_with_87c14(staged_object_tree, staged_motion_link, staged_link_shape_motion, staged_scalar);
            break;
        case 0x8000000:
            command_setup_9b94_with_8ab48(staged_object_tree, staged_motion_link, staged_link_shape_motion, staged_scalar);
            break;
        }
    }
}
