typedef unsigned int u32;
typedef float f32;

extern void *staged_object_tree;
extern u32 staged_command;
extern void *staged_motion_link;
extern f32 staged_scalar;
extern void *staged_render_flags; /* render-flags word (u32 in fn_801CF248.c) */

extern void scene_render_layered_pass(void);

/* `flags` is a render-flags word carried as a pointer-sized value. */
void render_command_run_00800000(void *first, void *second, void *flags, f32 value) {
    staged_object_tree = first;
    staged_command = 0x800000;
    staged_motion_link = second;
    staged_scalar = value;
    staged_render_flags = flags;
    scene_render_layered_pass();
}
