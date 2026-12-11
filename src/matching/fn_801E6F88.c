typedef unsigned int u32;
typedef float f32;

typedef struct ModelDrawBlendedMotionsValues {
    u32 field_00;
    u32 field_04;
    f32 field_08;
    f32 field_0C;
} ModelDrawBlendedMotionsValues;

typedef struct ModelDrawBlendedMotionsPair {
    u32 field_00;
    u32 field_04;
} ModelDrawBlendedMotionsPair;

extern u32 model_draw_current_handle;

extern void model_draw_with_staged_command(u32 arg0, u32 arg1);
extern void model_chunk_skip_ninja_header(u32 *arg0);
extern void frame_callbacks_run_0_and_3(u32 arg0);
extern void frame_callbacks_run_2_and_5(u32 arg0);
extern void render_command_run_00200000(u32 arg0, u32 arg1, f32 arg2, u32 arg3);
extern void render_command_run_00100000(u32 arg0, u32 arg1, f32 arg2, u32 arg3);
extern void render_command_run_00400000(u32 arg0, u32 arg1, f32 arg2, u32 arg3);
extern void render_command_run_00020000(u32 arg0, u32 arg1, u32 arg2, f32 arg3, u32 arg4);
extern void render_command_run_02000000(u32 arg0, u32 arg1, f32 arg2, u32 arg3, u32 arg4);
extern void render_command_run_01000000(u32 arg0, u32 arg1, f32 arg2, u32 arg3, u32 arg4);
extern void render_command_run_04000000(u32 arg0, u32 arg1, f32 arg2, u32 arg3, u32 arg4);

/*
 * Blended render path: selects a staged renderer command from kind and
 * the optional value/pair inputs; with neither it delegates to model_draw_with_staged_command.
 */
void model_draw_blended_motions(u32 kind, u32 handle, f32 value, ModelDrawBlendedMotionsValues *values,
                 ModelDrawBlendedMotionsPair *pair) {
    if (values == 0 && pair == 0) {
        model_draw_with_staged_command(kind, handle);
        return;
    }

    model_draw_current_handle = handle;
    model_chunk_skip_ninja_header(&handle);
    frame_callbacks_run_0_and_3(handle);

    /* Values only: commands 0x00200000 / 0x00100000 / 0x00400000. */
    if (pair == 0) {
        switch (kind & 0x7F) {
        case 0:
            render_command_run_00200000(handle, (u32)values, value, kind);
            break;
        case 1:
            render_command_run_00100000(handle, (u32)values, value, kind);
            break;
        case 2:
            render_command_run_00400000(handle, (u32)values, value, kind);
            break;
        case 3:
            render_command_run_00400000(handle, (u32)values, value, kind);
            break;
        }
    /* Exactly one pair word set: single-input command 0x00020000. */
    } else if (pair->field_00 == 0 && pair->field_04 != 0) {
        render_command_run_00020000(handle, values->field_04, pair->field_04, values->field_0C,
                    kind + 0xF);
    } else if (pair->field_00 != 0 && pair->field_04 == 0) {
        render_command_run_00020000(handle, values->field_00, pair->field_00, values->field_08,
                    kind + 0xF);
    } else {
        /* Both or neither pair word set: commands 0x02000000 / 0x01000000 / 0x04000000. */
        u32 adjusted = kind + 0xF;

        switch (adjusted & 0x7F) {
        case 0xF:
            render_command_run_02000000(handle, (u32)values, value, (u32)pair, adjusted);
            break;
        case 0x10:
            render_command_run_01000000(handle, (u32)values, value, (u32)pair, adjusted);
            break;
        case 0x11:
            render_command_run_04000000(handle, (u32)values, value, (u32)pair, adjusted);
            break;
        case 0x12:
            render_command_run_04000000(handle, (u32)values, value, (u32)pair, adjusted);
            break;
        }
    }

    frame_callbacks_run_2_and_5(handle);
}
