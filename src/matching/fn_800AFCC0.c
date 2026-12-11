typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ScreenTransitionStartGridVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} ScreenTransitionStartGridVertex;

typedef struct ScreenTransitionStartGridTransition {
    s32 mode;
    ScreenTransitionStartGridVertex *entries;
    u16 count;
    u16 a;
    u16 b;
    u16 limit;
    u32 sequence;
    f32 scale;
    f32 depth;
} ScreenTransitionStartGridTransition;

typedef struct ScreenTransitionStartGridStrip {
    ScreenTransitionStartGridVertex *vertices;
    s16 count;
    s16 mode;
    f32 x;
    f32 y;
    f32 phase_10;
    f32 phase_14;
    f32 rate_18;
} ScreenTransitionStartGridStrip;

typedef struct ScreenTransitionStartGridRender {
    u32 flags;
    u8 pad_04[0x94];
} ScreenTransitionStartGridRender;

typedef struct ScreenTransitionStartGridTask {
    u8 pad_00[0x24];
    s32 *payload_24;
    s32 storage_28[2];
} ScreenTransitionStartGridTask;

extern void *task_layer6;

extern void arena_free_list0(void *resource);
extern s32 fn_8025A1A4(f32 value);
extern void *arena_allocate_counted_list0(u32 count, u32 size);
extern void screen_transition_task(void);
extern void screen_transition_create_capture(void);
extern ScreenTransitionStartGridTask *task_create_payload_after_parent(void *owner, void *callback, s32 size);

/* The screen-transition module's private state (owned by the screen_transition_reset
 * unit); addressing all three from one section base needs the objects to be
 * translation-unit-local here as in retail. */
static ScreenTransitionStartGridTransition screen_transition_grid;
static ScreenTransitionStartGridStrip screen_transition_wave;
static ScreenTransitionStartGridRender screen_transition_render;

static inline f32 fn_800AFCC0_rate(double value)
{
    if (0.0f == (f32)value) {
        return 0.033333335f;
    }
    return 1.0f / (f32)value;
}

/* Retail tests each slot twice (outer guard plus the release macro). */
#define RELEASE(slot) if (slot) { arena_free_list0(slot); slot = 0; }

/* Matching-only emission-order aid: the unit's earlier functions touch the
 * first record before this one, which fixes the retail layout; the function
 * selector drops this helper's text. */
ScreenTransitionStartGridTransition *fn_800AFCC0_state(void)
{
    return &screen_transition_grid;
}

void *screen_transition_start_grid(f32 depth, f32 steps, f32 scale, f32 limit, f32 speed, s8 mode, s8 flagged)
{
    ScreenTransitionStartGridTransition *state;
    ScreenTransitionStartGridTask *task;
    s32 row;
    s32 col;
    s32 quad;
    f32 base;
    f32 v0;
    f32 v1;
    f32 y0;
    f32 y1;
    f32 x0;
    f32 x1;
    f32 width;
    f32 height;

    if (screen_transition_wave.vertices) {
        RELEASE(screen_transition_wave.vertices);
    }
    if (screen_transition_grid.entries) {
        RELEASE(screen_transition_grid.entries);
    }

    state = &screen_transition_grid;
    state->count = (s16)speed;
    state->a = 0;
    state->b = (s16)steps;
    state->sequence = 0;
    state->scale = scale;
    state->depth = depth;
    state->mode = mode;

    switch (state->mode) {
    case 5:
        screen_transition_create_capture();
        break;
    case 6:
        state->scale = fn_800AFCC0_rate(scale);
        screen_transition_grid.entries = arena_allocate_counted_list0(1, fn_8025A1A4(24.0f * (4.0f * (speed * speed))));
        width = 640.0f / speed;
        height = 480.0f / speed;
        for (row = 0; (f32)row < speed; row++) {
            base = 4.0f * ((f32)row * speed);
            y0 = (f32)row * height;
            v0 = 0.001953125f * y0;
            y1 = (f32)(row + 1) * height;
            v1 = 0.001953125f * y1;
            for (col = 0; (f32)col < speed; col++) {
                quad = (s32)(base + (f32)(col * 4));
                screen_transition_grid.entries[quad + 0].x = screen_transition_grid.entries[quad + 1].x = x0 = (f32)col * width;
                screen_transition_grid.entries[quad + 2].x = screen_transition_grid.entries[quad + 3].x = x1 = (f32)(col + 1) * width;
                screen_transition_grid.entries[quad + 0].y = screen_transition_grid.entries[quad + 2].y = y0;
                screen_transition_grid.entries[quad + 1].y = screen_transition_grid.entries[quad + 3].y = y1;
                screen_transition_grid.entries[quad + 0].z = screen_transition_grid.entries[quad + 1].z = screen_transition_grid.entries[quad + 2].z = screen_transition_grid.entries[quad + 3].z = depth;
                screen_transition_grid.entries[quad + 0].u = screen_transition_grid.entries[quad + 1].u = 0.0009765625f * x0;
                screen_transition_grid.entries[quad + 2].u = screen_transition_grid.entries[quad + 3].u = 0.0009765625f * x1;
                screen_transition_grid.entries[quad + 0].v = screen_transition_grid.entries[quad + 2].v = v0;
                screen_transition_grid.entries[quad + 1].v = screen_transition_grid.entries[quad + 3].v = v1;
                screen_transition_grid.entries[quad + 0].color = screen_transition_grid.entries[quad + 1].color = screen_transition_grid.entries[quad + 2].color = screen_transition_grid.entries[quad + 3].color = 0xFFFFFFFF;
            }
        }
        break;
    }

    if (flagged) {
        screen_transition_render.flags |= 8;
    }
    if (!limit) {
        screen_transition_grid.limit = 30;
    } else {
        screen_transition_grid.limit = (s16)limit;
    }
    if (state->b == 0) {
        state->b = 1;
    }
    screen_transition_render.flags |= 1;
    if (screen_transition_render.flags & 1) {
        if (!(screen_transition_render.flags & 4)) {
            task = task_create_payload_after_parent(task_layer6, screen_transition_task, 0x28);
            if (task) {
                task->payload_24 = task->storage_28;
                task->payload_24[0] = 0;
                task->payload_24[1] = 1;
                screen_transition_render.flags |= 4;
            }
        }
    }
}
