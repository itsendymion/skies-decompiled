extern void model_draw_pass_level_to_renderer(int arg0);
extern void material_set_lod_hook(void (*callback)(int));
extern int model_lod_control_args[];

/*
 * Installs the default {1, 1, 0} configuration for model_draw_pass_level_to_renderer and
 * registers that callback through material_set_lod_hook.
 */
void model_draw_install_default_config(void) {
    model_lod_control_args[0] = 1;
    model_lod_control_args[1] = 1;
    model_lod_control_args[2] = 0;
    material_set_lod_hook(model_draw_pass_level_to_renderer);
}
