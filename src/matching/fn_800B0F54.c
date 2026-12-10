typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn800B0F54Transition {
    s32 mode;
    void *entries;
    u16 count;
    u16 a;
    u16 b;
    u16 limit;
    u32 sequence;
    f32 scale;
    f32 depth;
} Fn800B0F54Transition;

typedef struct Fn800B0F54Capture {
    u32 mode;
    u16 count;
    u8 pad_06[0x16];
} Fn800B0F54Capture;

typedef struct Fn800B0F54Render {
    u32 flags;
    u8 state_04[0x28];
    u32 field_2C;
    u8 pad_30[4];
    void *buffer;
    u32 id;
    u8 pad_3C[0x5C];
} Fn800B0F54Render;

extern void memset(void *destination, s32 value, u32 size);
extern void draw_context_init_default(void *state);

/* The screen-transition module's private state. All three objects are
 * addressed from one section base in retail, which the compiler only emits
 * for translation-unit-local data; the split exposes them as global symbols
 * for the neighbouring functions of the same unit. */
static Fn800B0F54Transition screen_transition_grid;
static Fn800B0F54Capture screen_transition_wave;
static Fn800B0F54Render screen_transition_render;

void screen_transition_reset(void)
{
    memset(&screen_transition_grid, 0, sizeof(screen_transition_grid));
    memset(&screen_transition_wave, 0, sizeof(screen_transition_wave));
    screen_transition_wave.mode = 0;
    screen_transition_grid.entries = 0;
    screen_transition_wave.count = 0;
    screen_transition_render.flags = 0;
    screen_transition_render.field_2C = 0;
    screen_transition_render.buffer = 0;
    draw_context_init_default(screen_transition_render.state_04);
}
