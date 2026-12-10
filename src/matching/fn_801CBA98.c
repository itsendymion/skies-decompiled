typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn801CBA98Entry {
    f32 opacity_00;
    s32 color_04;
    f32 depth_08;
} Fn801CBA98Entry;

typedef struct Fn801CBA98Object {
    char pad_00[0x18];
    u8 flags_18;
} Fn801CBA98Object;

extern f32 fade_steps;
extern f32 fade_level;
extern s32 fade_toward_black;
extern s32 screen_fading;
extern s32 fade_overlay_shown;
extern s32 fade_quad_count;
extern s32 fade_colour; /* the u32 overlay colour (fade_queue_overlay_quad) */
extern s32 fade_task_kill_requested;
extern Fn801CBA98Entry fade_quads[4];
extern const f32 lbl_8034BCEC;
extern const f32 lbl_8034BCE0;
extern const f32 lbl_8034BCE4;
extern const f32 lbl_8034BCF4;

void fade_task(Fn801CBA98Object *object)
{
    f32 span = fade_steps - lbl_8034BCEC;
    f32 opacity;
    s32 count;

    if (span <= lbl_8034BCE0) {
        span = lbl_8034BCEC;
    }
    screen_fading = 1;
    fade_overlay_shown = 1;
    if (fade_toward_black == 1) {
        fade_level += lbl_8034BCEC / span;
        if (fade_level >= lbl_8034BCEC) {
            screen_fading = 0;
            fade_level = lbl_8034BCEC;
            fade_steps = lbl_8034BCE4;
        }
    } else {
        fade_level -= lbl_8034BCEC / span;
        if (fade_level <= lbl_8034BCE0) {
            fade_overlay_shown = 0;
            screen_fading = 0;
            fade_level = lbl_8034BCE0;
            fade_steps = lbl_8034BCE4;
        }
    }
    count = fade_quad_count;
    opacity = fade_level;
    if (count < 4) {
        fade_quads[count].opacity_00 = opacity;
        fade_quads[count].color_04 = fade_colour;
        fade_quads[count].depth_08 = lbl_8034BCF4;
        fade_quad_count = count + 1;
    }
    if (fade_task_kill_requested == 1) {
        object->flags_18 |= 0x40;
    }
}
