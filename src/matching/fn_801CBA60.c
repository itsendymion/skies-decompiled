typedef float f32;
typedef unsigned int u32;

typedef struct FadeQueueOverlayQuadRecord {
    f32 opacity_00;
    u32 color_04;
    f32 depth_08;
} FadeQueueOverlayQuadRecord;

extern int fade_quad_count;
extern u32 fade_colour;
extern FadeQueueOverlayQuadRecord fade_quads[];

/* Queues an overlay quad (up to four entries in fade_quads) with the given
   opacity and depth in the current overlay colour fade_colour. */
void fade_queue_overlay_quad(f32 opacity, f32 depth) {
    int index;
    u32 color;

    if (fade_quad_count >= 4) {
        return;
    }
    index = fade_quad_count;
    color = fade_colour;
    fade_quads[index].opacity_00 = opacity;
    fade_quads[index].color_04 = color;
    fade_quads[index].depth_08 = depth;
    fade_quad_count = index + 1;
}
