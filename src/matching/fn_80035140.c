typedef unsigned char u8;

extern void *battle_secondary_render_flags;
extern void render_command_run_00000040(void *arg0, void *global);
extern void render_command_run_00000080(void *arg0, void *global);
extern void render_command_run_00000010(void *arg0, void *global);
extern void render_command_run_00000020(void *arg0, void *global);

void battle_model_dispatch_op1(void *arg0, int mode) {
    switch ((u8)mode) {
    case 2:
        render_command_run_00000040(arg0, battle_secondary_render_flags);
        break;
    case 4:
        render_command_run_00000080(arg0, battle_secondary_render_flags);
        break;
    case 1:
        render_command_run_00000010(arg0, battle_secondary_render_flags);
        break;
    case 0:
        render_command_run_00000020(arg0, battle_secondary_render_flags);
        break;
    }
}
