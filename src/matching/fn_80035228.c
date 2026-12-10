typedef unsigned char u8;

extern void *battle_secondary_render_flags; /* render-flags word (e.g. 0x85000), not a pointer */
extern void render_command_run_00400000(void *arg0, void *arg1, float value, void *flags);
extern void render_command_run_00800000(void *arg0, void *arg1, float value, void *flags);
extern void render_command_run_00100000(void *arg0, void *arg1, float value, void *flags);
extern void render_command_run_00200000(void *arg0, void *arg1, float value, void *flags);

void battle_model_dispatch_op2_scalar(void *arg0, void *arg1, float value, int mode) {
    switch ((u8)mode) {
    case 2:
        render_command_run_00400000(arg0, arg1, value, battle_secondary_render_flags);
        break;
    case 4:
        render_command_run_00800000(arg0, arg1, value, battle_secondary_render_flags);
        break;
    case 1:
        render_command_run_00100000(arg0, arg1, value, battle_secondary_render_flags);
        break;
    case 0:
        render_command_run_00200000(arg0, arg1, value, battle_secondary_render_flags);
        break;
    }
}
