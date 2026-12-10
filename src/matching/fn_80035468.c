typedef unsigned char u8;

extern void *battle_secondary_render_flags;
extern void render_command_run_04000000(void *arg0, void *arg1, void *arg2, float value, void *global);
extern void render_command_run_08000000(void *arg0, void *arg1, void *arg2, float value, void *global);
extern void render_command_run_01000000(void *arg0, void *arg1, void *arg2, float value, void *global);
extern void render_command_run_02000000(void *arg0, void *arg1, void *arg2, float value, void *global);

void battle_model_dispatch_op3_scalar_alt(void *arg0, void *arg1, void *arg2, float value, int mode) {
    switch ((u8)mode) {
    case 2:
        render_command_run_04000000(arg0, arg1, arg2, value, battle_secondary_render_flags);
        break;
    case 4:
        render_command_run_08000000(arg0, arg1, arg2, value, battle_secondary_render_flags);
        break;
    case 1:
        render_command_run_01000000(arg0, arg1, arg2, value, battle_secondary_render_flags);
        break;
    case 0:
        render_command_run_02000000(arg0, arg1, arg2, value, battle_secondary_render_flags);
        break;
    }
}
