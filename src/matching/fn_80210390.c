typedef float f32;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ScriptFadeQuadDrawRecord {
    f32 first;
    f32 second;
    f32 depth;
    u32 flags;
} ScriptFadeQuadDrawRecord;

extern f32 screen_depth_map_range(f32 value);
extern void render_set_blend_side(s32 index, s32 value);
extern void primitive_begin_coloured_strip_2d(s32 value);
extern void primitive_draw_coloured_strip_2d(ScriptFadeQuadDrawRecord *records, s32 count);
extern void primitive_end_coloured_strip_2d(void);

void script_fade_quad_draw(u32 *flags, f32 value, f32 first0, f32 first1,
                 f32 second0, f32 second1)
{
    ScriptFadeQuadDrawRecord records[4];
    f32 depth = screen_depth_map_range(value);

    records[0].first = first0;
    records[0].second = second0;
    records[0].depth = depth;
    records[0].flags = *flags;

    records[1].first = first1;
    records[1].second = second0;
    records[1].depth = depth;
    records[1].flags = *flags;

    records[2].first = first0;
    records[2].second = second1;
    records[2].depth = depth;
    records[2].flags = *flags;

    records[3].first = first1;
    records[3].second = second1;
    records[3].depth = depth;
    records[3].flags = *flags;

    render_set_blend_side(0, 8);
    render_set_blend_side(1, 6);
    primitive_begin_coloured_strip_2d(1);
    primitive_draw_coloured_strip_2d(records, 4);
    primitive_end_coloured_strip_2d();
}
