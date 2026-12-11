typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ScreenTransitionStartWaveVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} ScreenTransitionStartWaveVertex;

typedef struct ScreenTransitionStartWaveTransition {
    s32 mode;
    void *entries;
    u16 count;
    u16 a;
    u16 b;
    u16 limit;
    u32 sequence;
    f32 scale;
    f32 depth;
} ScreenTransitionStartWaveTransition;

typedef struct ScreenTransitionStartWaveStrip {
    ScreenTransitionStartWaveVertex *vertices;
    s16 count;
    s16 mode;
    f32 x;
    f32 y;
    f32 phase_10;
    f32 phase_14;
    f32 rate_18;
} ScreenTransitionStartWaveStrip;

typedef struct ScreenTransitionStartWaveRender {
    u32 flags;
    u8 pad_04[0x94];
} ScreenTransitionStartWaveRender;

typedef struct ScreenTransitionStartWaveTask {
    u8 pad_00[0x24];
    s32 *payload_24;
    s32 storage_28[2];
} ScreenTransitionStartWaveTask;

extern void *task_layer6;

extern void arena_free_list0(void *resource);
extern s32 fn_8025A1A4(f32 value);
extern void *arena_allocate_counted_list0(u32 count, u32 size);
extern void screen_transition_task(void);
extern ScreenTransitionStartWaveTask *task_create_payload_after_parent(void *owner, void *callback, s32 size);

/* The screen-transition module's private state (owned by the screen_transition_reset
 * unit); addressing all three from one section base needs the objects to be
 * translation-unit-local here as in retail. */
static ScreenTransitionStartWaveTransition screen_transition_grid;
static ScreenTransitionStartWaveStrip screen_transition_wave;
static ScreenTransitionStartWaveRender screen_transition_render;

/* Pairs of strip vertices needed to cover the screen at this wipe speed. */
#define PAIR_COUNT(length, speed) (2.0f + (length) / (speed))

/* Retail tests each slot twice (outer guard plus the release macro). */
#define RELEASE(slot) if (slot) { arena_free_list0(slot); slot = 0; }

/* Matching-only emission-order aid: the unit's earlier functions touch the
 * first record before this one, which fixes the retail layout; the function
 * selector drops this helper's text. */
ScreenTransitionStartWaveTransition *fn_800B09C0_state(void)
{
    return &screen_transition_grid;
}

void *screen_transition_start_wave(f32 depth, f32 x, f32 y, f32 turns, f32 speed, s8 mode, s8 flagged)
{
    ScreenTransitionStartWaveVertex *vertex;
    ScreenTransitionStartWaveTask *task;
    f32 step;
    f32 shift;

    if (screen_transition_wave.vertices) {
        RELEASE(screen_transition_wave.vertices);
    }
    if (screen_transition_grid.entries) {
        RELEASE(screen_transition_grid.entries);
    }

    switch (mode) {
    case 0:
    case 2:
        {
            s32 k;
            s32 i;
            ScreenTransitionStartWaveVertex *out;

            vertex = arena_allocate_counted_list0(1, fn_8025A1A4(24.0f * PAIR_COUNT(1280.0f, speed)));
            screen_transition_wave.vertices = vertex;
            screen_transition_wave.count = (s16)PAIR_COUNT(1280.0f, speed);
            vertex[0].x = 0.0f;
            vertex[0].y = 0.0f;
            vertex[0].z = depth;
            vertex[0].u = 0.0f;
            vertex[0].v = 0.0f;
            if (mode == 2) {
                vertex[0].color = 0xFF7F7F7F;
            } else {
                vertex[0].color = 0xFFFFFFFF;
            }
            vertex[1].x = 0.0f;
            vertex[1].y = 480.0f;
            vertex[1].z = depth;
            vertex[1].u = 0.0f;
            vertex[1].v = 0.9375f;
            if (mode == 2) {
                vertex[1].color = 0xFF7F7F7F;
            } else {
                vertex[1].color = 0xFFFFFFFF;
            }
            out = vertex + 2;
            for (i = 2, k = 1; i < screen_transition_wave.count; k++, i += 2) {
                step = (f32)k * speed;
                shift = 0.0009765625f * step;
                out[0] = screen_transition_wave.vertices[0];
                out[0].x += step;
                out[0].u += shift;
                out[1] = screen_transition_wave.vertices[1];
                out[1].x += step;
                out[1].u += shift;
                out += 2;
            }
        }
        break;
    case 1:
    case 3:
        {
            s32 k;
            ScreenTransitionStartWaveVertex *out;
            s32 i;

            vertex = arena_allocate_counted_list0(1, fn_8025A1A4(24.0f * PAIR_COUNT(960.0f, speed)));
            screen_transition_wave.vertices = vertex;
            screen_transition_wave.count = (s16)PAIR_COUNT(960.0f, speed);
            vertex[0].x = 0.0f;
            vertex[0].y = 0.0f;
            vertex[0].z = depth;
            vertex[0].u = 0.0f;
            vertex[0].v = 0.0f;
            if (mode == 3) {
                vertex[0].color = 0xFF7F7F7F;
            } else {
                vertex[0].color = 0xFFFFFFFF;
            }
            vertex[1].x = 640.0f;
            vertex[1].y = 0.0f;
            vertex[1].z = depth;
            vertex[1].u = 0.625f;
            vertex[1].v = 0.0f;
            if (mode == 3) {
                vertex[1].color = 0xFF7F7F7F;
            } else {
                vertex[1].color = 0xFFFFFFFF;
            }
            out = vertex + 2;
            for (i = 2, k = 1; i < screen_transition_wave.count; k++, i += 2) {
                step = (f32)k * speed;
                shift = 0.001953125f * step;
                out[0] = screen_transition_wave.vertices[0];
                out[0].y += step;
                out[0].v += shift;
                out[1] = screen_transition_wave.vertices[1];
                out[1].y += step;
                out[1].v += shift;
                out += 2;
            }
        }
        break;
    default:
        return 0;
    }

    screen_transition_wave.mode = mode;
    screen_transition_wave.x = x;
    screen_transition_wave.y = y;
    screen_transition_wave.phase_14 = 0.0f;
    screen_transition_wave.phase_10 = 0.0f;
    if (flagged) {
        screen_transition_render.flags |= 8;
    }
    if (!turns) {
        screen_transition_wave.rate_18 = 0.05235988f;
    } else {
        screen_transition_wave.rate_18 = 6.2831855f / turns;
    }
    screen_transition_render.flags |= 1;
    if (screen_transition_render.flags & 1) {
        if (!(screen_transition_render.flags & 4)) {
            task = task_create_payload_after_parent(task_layer6, screen_transition_task, 0x28);
            if (task) {
                task->payload_24 = task->storage_28;
                task->payload_24[0] = 0;
                task->payload_24[1] = 0;
                screen_transition_render.flags |= 4;
            }
        }
    }
}
