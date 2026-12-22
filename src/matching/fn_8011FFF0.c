typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BeamQuadBuildVec3 {
    f32 x;
    f32 y;
    f32 z;
} BeamQuadBuildVec3;

typedef struct BeamQuadBuildVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} BeamQuadBuildVertex;

typedef struct BeamQuadBuildPalette {
    u32 colors[4];
} BeamQuadBuildPalette;

extern const BeamQuadBuildPalette beam_quad_colors;

extern f32 math_signed_sqrt(double value);
extern u32 fn_8025A1A4(f32 value);

void beam_quad_build(f32 alpha, const BeamQuadBuildVec3 *start, const BeamQuadBuildVec3 *end, BeamQuadBuildVertex *vertices, const BeamQuadBuildPalette *palette)
{
    BeamQuadBuildPalette colors;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 start_x;
    f32 end_x;
    f32 start_y;
    f32 end_y;
    f32 start_z;
    f32 end_z;
    f32 scale;
    f32 length;
    u32 color;
    const u32 *palette_colors;

    if (palette != 0) {
        palette_colors = &colors.colors[3];
        colors.colors[0] = palette->colors[0];
        colors.colors[1] = palette->colors[0];
        colors.colors[2] = palette->colors[0];
        colors.colors[3] = palette->colors[0];
    } else {
        palette_colors = &colors.colors[3];
        colors = beam_quad_colors;
    }
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    start_y = start->y;
    end_y = end->y;
    start_x = start->x;
    dy = start_y - end_y;
    end_x = end->x;
    start_z = start->z;
    dx = start_x - end_x;
    end_z = end->z;
    dz = start_z - end_z;
    length = dx * dx + dy * dy + dz * dz;
    scale = 0.0f;
    if (length) {
        scale = 1.0f / math_signed_sqrt(length);
    }
    scale = 0.04f * scale;
    dx *= scale;
    dy *= scale;
    dz *= scale;
    color = palette_colors[-3];
    color = (color & 0x00FFFFFF) | (fn_8025A1A4(alpha * (f32)(color >> 24)) << 24);
    vertices[0].x = start_x + dx;
    vertices[0].y = start_y - dy;
    vertices[0].z = start_z + dz;
    vertices[0].color = color;
    color = palette_colors[-2];
    color = (color & 0x00FFFFFF) | (fn_8025A1A4(alpha * (f32)(color >> 24)) << 24);
    vertices[1].x = start_x - dx;
    vertices[1].y = start_y + dy;
    vertices[1].z = start_z - dz;
    vertices[1].color = color;
    dx *= 15.0f;
    dy *= 15.0f;
    dz *= 15.0f;
    color = palette_colors[-1];
    color = (color & 0x00FFFFFF) | (fn_8025A1A4(alpha * (f32)(color >> 24)) << 24);
    vertices[2].x = end_x + dx;
    vertices[2].y = end_y - dy;
    vertices[2].z = end_z + dz;
    vertices[2].color = color;
    color = palette_colors[0];
    color = (color & 0x00FFFFFF) | (fn_8025A1A4(alpha * (f32)(color >> 24)) << 24);
    vertices[3].x = end_x - dx;
    vertices[3].y = end_y + dy;
    vertices[3].z = end_z - dz;
    vertices[3].color = color;
}
