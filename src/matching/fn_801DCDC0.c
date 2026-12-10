typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Viewport {
    f32 field_00[2];
    f32 center_x;
    f32 center_y;
    f32 field_10[2];
    f32 scale;
    f32 factor_x;
    f32 factor_y;
} Viewport;

extern const f32 lbl_8034BEE8;
extern Viewport projection_state;

/* Maps a screen position and depth back through the viewport centre and scale. */
void viewport_unproject_point(Vec3f *out, f32 x, f32 y, f32 z) {
    f32 sign;
    f32 factor_y;
    f32 center_x;
    f32 scale;
    f32 depth;
    f32 dy;
    f32 dx;

    sign = lbl_8034BEE8;
    depth = sign * z;
    dy = y - projection_state.center_y;
    center_x = projection_state.center_x;
    scale = projection_state.scale;
    dx = x - center_x;
    factor_y = projection_state.factor_y;
    out->x = (depth * dx) / (scale * projection_state.factor_x);
    out->y = (sign * (depth * dy)) / (scale * factor_y);
    out->z = z;
}
