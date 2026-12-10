typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Context {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} Context;

typedef struct GlobalState {
    u8 pad_0000[0x15CC];
    s32 field_15CC;
} GlobalState;

extern GlobalState field_script_state;
extern void script_tasks_destroy_bulk(void *cursor);
extern void script_camera_path_free(void);

s32 script_cmd_camera_end(u32 flags, Context *context)
{
    if ((flags & 1) != 0) {
        u8 *cursor = context->cursor_1C;
        context->cursor_1C = cursor + 4;
        script_tasks_destroy_bulk(cursor);
        script_camera_path_free();
        field_script_state.field_15CC = 0;
    }
    return 0;
}
