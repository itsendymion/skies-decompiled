typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Context {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} Context;

extern void camera_selector_set_idle(u32 flags);

s32 script_cmd_camera_selector_idle(u32 flags, Context *context)
{
    if ((flags & 1) != 0) {
        u8 *cursor = context->cursor_1C;
        camera_selector_set_idle(flags);
        context->cursor_1C = cursor + 4;
    }
    return 0;
}
