typedef float f32;

extern int model_lod_control_args[];
extern f32 texture_lod_bias_levels[];

extern void render_set_lod_controls(f32 arg0, int arg1, int arg2, int arg3);

void model_draw_pass_level_to_renderer(int index) {
    int *args = model_lod_control_args;
    f32 value = texture_lod_bias_levels[index];

    render_set_lod_controls(
        value,
        args[0],
        args[1],
        args[2]
    );
}
