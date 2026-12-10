typedef unsigned int u32;
typedef float f32;

extern int actor_draw_state_latched;
extern u32 model_draw_current_handle;

extern void model_draw_with_staged_command(u32 kind, u32 handle);
extern void model_chunk_skip_ninja_header(u32 *handle);
extern void *model_chunk_skip_known_header(void *value);
extern void frame_callbacks_run_0_and_3(u32 handle);
extern void frame_callbacks_run_2_and_5(u32 handle);
extern void render_command_run_00002000(u32 handle, u32 value, f32 amount, u32 kind);
extern void render_command_run_00001000(u32 handle, u32 value, f32 amount, u32 kind);
extern void render_command_run_00004000(u32 handle, u32 value, f32 amount, u32 kind);
extern void render_command_run_00020000(u32 handle, u32 value0, u32 value1, f32 amount,
                       u32 kind);
extern void render_command_run_00010000(u32 handle, u32 value0, u32 value1, f32 amount,
                       u32 kind);
extern void render_command_run_00040000(u32 handle, u32 value0, u32 value1, f32 amount,
                       u32 kind);

void model_draw_with_motions(int kind, u32 handle, f32 amount, void *value0, void *value1) {
    if (value0 == 0) {
        model_draw_with_staged_command(kind, handle);
        return;
    }

    model_draw_current_handle = handle;
    model_chunk_skip_ninja_header(&handle);
    value0 = model_chunk_skip_known_header(value0);

    if ((kind & 0x7F) >= 5 && actor_draw_state_latched != -1) {
        kind -= 5;
    }

    frame_callbacks_run_0_and_3(handle);
    value1 = model_chunk_skip_known_header(value1);

    if (value1 == 0) {
        switch (kind & 0x7F) {
        case 0:
            render_command_run_00002000(handle, (u32)value0, amount, kind);
            break;
        case 1:
            render_command_run_00001000(handle, (u32)value0, amount, kind);
            break;
        case 2:
            render_command_run_00004000(handle, (u32)value0, amount, kind);
            break;
        case 3:
            render_command_run_00004000(handle, (u32)value0, amount, kind);
            break;
        }
    } else {
        u32 adjusted = kind + 0xF;

        switch (adjusted & 0x7F) {
        case 0xF:
            render_command_run_00020000(handle, (u32)value0, (u32)value1, amount, adjusted);
            break;
        case 0x10:
            render_command_run_00010000(handle, (u32)value0, (u32)value1, amount, adjusted);
            break;
        case 0x11:
            render_command_run_00040000(handle, (u32)value0, (u32)value1, amount, adjusted);
            break;
        case 0x12:
            render_command_run_00040000(handle, (u32)value0, (u32)value1, amount, adjusted);
            break;
        }
    }

    frame_callbacks_run_2_and_5(handle);
}
