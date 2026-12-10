typedef unsigned char u8;

extern void *battle_secondary_render_flags; /* render-flags word (e.g. 0x85000), not a pointer */
extern void render_command_run_00400000(void *arg0, void *arg1, void *flags, float scale);
extern void render_command_run_00800000(void *arg0, void *arg1, void *flags, float scale);
extern void render_command_run_00100000(void *arg0, void *arg1, void *flags, float scale);
extern void render_command_run_00200000(void *arg0, void *arg1, void *flags, float scale);

void battle_model_dispatch_op2(void *arg0, void *arg1, int mode, float scale) {
    switch ((u8)mode) {
    case 2:
        render_command_run_00400000(arg0, arg1, battle_secondary_render_flags, scale);
        break;
    case 4:
        render_command_run_00800000(arg0, arg1, battle_secondary_render_flags, scale);
        break;
    case 1:
        render_command_run_00100000(arg0, arg1, battle_secondary_render_flags, scale);
        break;
    case 0:
        render_command_run_00200000(arg0, arg1, battle_secondary_render_flags, scale);
        break;
    }
}
