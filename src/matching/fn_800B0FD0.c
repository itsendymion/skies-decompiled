typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ScreenTransitionTaskPayload {
    u8 pad_00[4];
    s32 mode_04;
} ScreenTransitionTaskPayload;

typedef struct ScreenTransitionTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    ScreenTransitionTaskPayload *payload_24;
} ScreenTransitionTaskTask;

typedef struct ScreenTransitionTaskTransition {
    s32 mode;
    void *entries;
    u8 pad_08[0x14];
} ScreenTransitionTaskTransition;

typedef struct ScreenTransitionTaskRender {
    u32 flags;
    u8 state_04[0x94];
} ScreenTransitionTaskRender;

extern ScreenTransitionTaskTransition screen_transition_grid;
extern ScreenTransitionTaskRender screen_transition_render;

extern void capture_copy_frame(void);
extern void render_set_texture_filter(s32 value);
extern void screen_transition_wave_draw(void);
extern void screen_transition_grid_draw(void);
extern void screen_transition_swirl(void);

void screen_transition_task(ScreenTransitionTaskTask *task)
{
    u8 flags = task->flags_18;
    ScreenTransitionTaskPayload *payload = task->payload_24;

    if (flags & 0x20) {
        task->flags_18 = flags | 0x40;
        return;
    }
    switch (task->state_19) {
    case 0:
    case 0xFE:
        task->state_19 = 0x0A;
    case 0x0A:
        switch (payload->mode_04) {
        case 0:
            if (!(screen_transition_render.flags & 1)) {
                task->state_19 = 0xFF;
                return;
            }
            capture_copy_frame();
            if (!(screen_transition_render.flags & 8)) {
                render_set_texture_filter(0);
            }
            screen_transition_wave_draw();
            render_set_texture_filter(0x2000);
            break;
        case 1: {
            u32 render_flags = screen_transition_render.flags;

            if (!(render_flags & 1)) {
                task->state_19 = 0xFF;
                return;
            }
            if (!(render_flags & 8)) {
                render_set_texture_filter(0);
            }
            if (screen_transition_grid.mode == 6) {
                screen_transition_grid_draw();
            } else {
                screen_transition_swirl();
            }
            render_set_texture_filter(0x2000);
            break;
        }
        }
        break;
    case 0xFF:
        task->flags_18 = flags | 0x40;
        break;
    }
}
