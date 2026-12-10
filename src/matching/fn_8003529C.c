typedef unsigned char u8;

extern void *battle_secondary_render_flags;
extern void motion_set_unwrapped_blend(int value);
extern void render_command_run_00004000(void *arg0, void *arg1, float value, void *global);
extern void render_command_run_00008000(void *arg0, void *arg1, float value, void *global);
extern void render_command_run_00001000(void *arg0, void *arg1, float value, void *global);
extern void render_command_run_00002000(void *arg0, void *arg1, float value, void *global);

void battle_model_dispatch_animation(void *arg0, void *arg1, float value, int mode) {
    void *object = arg0;
    int kind = mode;
    void *resource = arg1;
    float frame = value;

    motion_set_unwrapped_blend(0);

    switch ((u8)kind) {
    case 2:
        render_command_run_00004000(object, resource, frame, battle_secondary_render_flags);
        break;
    case 4:
        render_command_run_00008000(object, resource, frame, battle_secondary_render_flags);
        break;
    case 1:
        render_command_run_00001000(object, resource, frame, battle_secondary_render_flags);
        break;
    case 0:
        render_command_run_00002000(object, resource, frame, battle_secondary_render_flags);
        break;
    }

    motion_set_unwrapped_blend(1);
}
