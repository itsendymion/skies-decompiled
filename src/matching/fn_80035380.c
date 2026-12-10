typedef unsigned char u8;

extern void *battle_secondary_render_flags;
extern void render_command_run_00004000(void *arg0, void *arg1, float value, void *global);
extern void render_command_run_00008000(void *arg0, void *arg1, float value, void *global);
extern void render_command_run_00001000(void *arg0, void *arg1, float value, void *global);
extern void render_command_run_00002000(void *arg0, void *arg1, float value, void *global);

void battle_model_dispatch_op2_scalar_alt(void *arg0, void *arg1, float value, int mode) {
    switch ((u8)mode) {
    case 2:
        render_command_run_00004000(arg0, arg1, value, battle_secondary_render_flags);
        break;
    case 4:
        render_command_run_00008000(arg0, arg1, value, battle_secondary_render_flags);
        break;
    case 1:
        render_command_run_00001000(arg0, arg1, value, battle_secondary_render_flags);
        break;
    case 0:
        render_command_run_00002000(arg0, arg1, value, battle_secondary_render_flags);
        break;
    }
}
