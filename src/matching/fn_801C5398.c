typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn801C5398Context {
    u8 pad0[8];
    u32 flags;
    u8 padC[0x10];
    u32 kind;
    u32 mode;
} Fn801C5398Context;

extern void camera_save_view(void);
extern void camera_capture_target(void);
extern void draw_context_init_default(Fn801C5398Context* context);
extern void draw_context_push(Fn801C5398Context* context);

/*
 * Saves the live view record camera_view into camera_saved_view (camera_save_view),
 * captures the camera target and pushes a default render state
 * (draw_context_init_default defaults, draw_context_push push).
 */
void menu_save_field_view(void) {
    Fn801C5398Context context;

    camera_save_view();
    camera_capture_target();
    draw_context_init_default(&context);
    draw_context_push(&context);
}
