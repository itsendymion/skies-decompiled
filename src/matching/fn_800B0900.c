typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ScreenTransitionReleaseTransition {
    s32 mode;
    void *entries;
    u16 count;
    u16 a;
    u16 b;
    u16 limit;
    u32 sequence;
    f32 scale;
    f32 depth;
} ScreenTransitionReleaseTransition;

typedef struct ScreenTransitionReleaseCapture {
    void *buffer;
    u16 count;
    u8 pad_06[0x16];
} ScreenTransitionReleaseCapture;

typedef struct ScreenTransitionReleaseRender {
    u32 flags;
    u8 state_04[0x28];
    u32 error_2C;
    u8 pad_30[4];
    void *resource_34;
    u32 id_38;
    u8 pad_3C[0x5C];
} ScreenTransitionReleaseRender;

extern void arena_free_list0(void *resource);
extern s32 render_texture_release_by_key(void *owner);

/* The screen-transition module's private state (owned by the screen_transition_reset
 * unit); addressing all three from one section base needs the objects to be
 * translation-unit-local here as in retail. */
static ScreenTransitionReleaseTransition screen_transition_grid;
static ScreenTransitionReleaseCapture screen_transition_wave;
static ScreenTransitionReleaseRender screen_transition_render;

/* Retail tests each slot twice (outer guard plus the release macro). */
#define RELEASE(slot) if (slot) { arena_free_list0(slot); slot = 0; }

/* Matching-only emission-order aid: the unit's earlier functions touch the
 * first record before this one, which fixes the retail layout; the function
 * selector drops this helper's text. */
ScreenTransitionReleaseTransition *fn_800B0900_state(void)
{
    return &screen_transition_grid;
}

void screen_transition_release(void)
{
    if (screen_transition_wave.buffer) {
        RELEASE(screen_transition_wave.buffer);
    }
    if (screen_transition_grid.entries) {
        RELEASE(screen_transition_grid.entries);
    }
    if (screen_transition_render.resource_34 != 0) {
        render_texture_release_by_key((void *)screen_transition_render.id_38);
        RELEASE(screen_transition_render.resource_34);
    }
    screen_transition_render.error_2C = 0;
    screen_transition_render.flags &= ~1u;
    screen_transition_render.flags &= ~4u;
}
