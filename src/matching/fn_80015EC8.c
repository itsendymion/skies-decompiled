typedef signed char s8;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleAreaQueryTriangleColor {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} BattleAreaQueryTriangleColor;

extern const f32 lbl_80348268;

extern void battle_spread_to_xz_direction(Vec3f *out, f32 value);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern void battle_object_local_to_world(Vec3f *input, Vec3f *output, void *object);
extern int battle_grid_collect_triangle(Vec3f *a, Vec3f *b, Vec3f *c, s8 *output);
extern void battle_draw_coloured_line(const Vec3f *first, const Vec3f *second, const BattleAreaQueryTriangleColor *color_a,
                        const BattleAreaQueryTriangleColor *color_b);

int battle_area_query_triangle(void *object, s8 *targets, s8 debug, f32 spread)
{
    int found;
    Vec3f corners[2];
    Vec3f screen[2];
    Vec3f extent;
    Vec3f apex;
    Vec3f origin = { 0.0f, 0.0f, 0.0f };
    BattleAreaQueryTriangleColor color_a;
    BattleAreaQueryTriangleColor color_b;

    battle_spread_to_xz_direction(&extent, spread);
    extent.x = lbl_80348268 * extent.x;
    extent.z = lbl_80348268 * extent.z;
    battle_vector_copy(&origin, &corners[0]);
    battle_vector_copy(&origin, &corners[1]);
    corners[0].x = corners[0].x + extent.x;
    corners[0].z = corners[0].z + extent.z;
    corners[1].x = corners[1].x - extent.x;
    corners[1].z = corners[1].z + extent.z;
    battle_object_local_to_world(&origin, &apex, object);
    battle_object_local_to_world(&corners[0], &screen[0], object);
    battle_object_local_to_world(&corners[1], &screen[1], object);
    found = battle_grid_collect_triangle(&apex, &screen[0], &screen[1], targets);
    if (debug) {
        color_a.red = 0xFF;
        color_a.green = 0xFF;
        color_a.blue = 0;
        color_a.alpha = 0;
        color_b.red = 0xFF;
        color_b.green = 0xFF;
        color_b.blue = 0;
        color_b.alpha = 0;
        battle_draw_coloured_line(&apex, &screen[0], &color_a, &color_b);
        battle_draw_coloured_line(&apex, &screen[1], &color_a, &color_b);
        battle_draw_coloured_line(&screen[0], &screen[1], &color_a, &color_b);
    }
    return found;
}
