typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct FadeResetToBlackVertex { f32 x; f32 y; f32 z; u32 color; } FadeResetToBlackVertex;

static const f32 lbl_8034BCE0 = 0.0f;
static const f32 lbl_8034BCE4 = 30.0f;
static const f32 lbl_8034BCEC = 1.0f;
static const f32 lbl_8034BCF4 = -1.0f;
static const f32 lbl_8034BCFC = 480.0f;
static const f32 lbl_8034BD00 = 640.0f;
extern FadeResetToBlackVertex fade_quad_vertices[4];
extern f32 fade_level, fade_steps;
extern s32 screen_fading, fade_colour, fade_toward_black, fade_task_kill_requested, fade_quad_count;
extern void *task_layer0;
extern f32 screen_depth_map_range(f32 value);
extern void fade_task(void);
extern void *task_create_after_parent(void *arg0, void (*arg1)(void));

void fade_reset_to_black(void) {
    f32 z;
    f32 state_b;
    f32 state_a;
    u32 color;

    z = screen_depth_map_range(lbl_8034BCF4);
    state_b = lbl_8034BCEC;
    state_a = lbl_8034BCE4;
    fade_steps = state_a;
    fade_toward_black = 1;
    fade_level = state_b;
    screen_fading = 0;
    fade_task_kill_requested = 0;
    color = 0xFF000000;
    fade_colour = color;
    fade_quad_vertices[0].x = lbl_8034BCE0;
    fade_quad_vertices[0].y = lbl_8034BCE0;
    fade_quad_vertices[0].z = z;
    fade_quad_vertices[0].color = color;
    fade_quad_vertices[1].x = lbl_8034BCE0;
    fade_quad_vertices[1].y = lbl_8034BCFC;
    fade_quad_vertices[1].z = z;
    fade_quad_vertices[1].color = color;
    fade_quad_vertices[2].x = lbl_8034BD00;
    fade_quad_vertices[2].y = lbl_8034BCE0;
    fade_quad_vertices[2].z = z;
    fade_quad_vertices[2].color = color;
    fade_quad_vertices[3].x = lbl_8034BD00;
    fade_quad_vertices[3].y = lbl_8034BCFC;
    fade_quad_vertices[3].z = z;
    fade_quad_vertices[3].color = color;
    fade_quad_count = 0;
    task_create_after_parent(task_layer0, fade_task);
}
