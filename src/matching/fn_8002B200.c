typedef unsigned int u32;
typedef signed short s16;
typedef float f32;

typedef struct BattleDrawConnectorContext {
    u32 words[10];
} BattleDrawConnectorContext;

typedef struct BattleDrawConnectorVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} BattleDrawConnectorVertex;

extern s16 target_box_pulse;
extern const f32 lbl_803484D4;
extern const f32 lbl_803484D8;
extern const f32 lbl_80348504;

extern void draw_context_init_default(BattleDrawConnectorContext *context);
extern void draw_context_pop(void *context);
extern int colour_is_translucent(u32 color);
extern f32 screen_depth_map_range(f32 value);
extern void primitive_coloured_strip_2d(BattleDrawConnectorVertex *vertices, int count, int mode);
extern void primitive_setup_lines(u32 color, int mode, f32 width);
extern void primitive_draw_lines_2d(f32 *points, int count, f32 depth);
extern void primitive_end_lines_2d(void);

void battle_draw_connector(s16 x1, s16 y1, s16 x2, s16 y2, int alternate)
{
    BattleDrawConnectorContext context;
    BattleDrawConnectorVertex vertices[3];
    f32 line[4];
    u32 color;
    u32 base;
    int mode;
    f32 depth;

    draw_context_init_default(&context);
    context.words[7] = 8;
    context.words[8] = 10;

    base = 0xFF9632;
    if (alternate == 0) {
        base = 0x32FF32;
    }
    color = base | ((u32)target_box_pulse << 24);
    mode = colour_is_translucent(color);
    depth = screen_depth_map_range(lbl_803484D8);

    if ((f32)__fabs((f32)(x1 - x2)) > lbl_80348504) {
        vertices[0].x = x1;
        vertices[0].y = y1;
        vertices[0].z = depth;
        vertices[0].color = color;
        vertices[1].x = x2;
        vertices[1].y = y2;
        vertices[1].z = depth;
        vertices[1].color = color;
        vertices[2].x = vertices[0].x;
        vertices[2].y = vertices[0].y - lbl_80348504;
        vertices[2].z = depth;
        vertices[2].color = color;
        primitive_coloured_strip_2d(vertices, 3, mode);
    } else {
        line[0] = x1;
        line[1] = y1;
        line[2] = x2;
        line[3] = y2;
        primitive_setup_lines(color, mode, lbl_803484D4);
        primitive_draw_lines_2d(line, 2, depth);
        primitive_end_lines_2d();
    }
    draw_context_pop(0);
}
