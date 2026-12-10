typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct TexCoord {
    s16 s;
    s16 t;
} TexCoord;

typedef struct Mesh {
    Vec3 *positions;
    u32 *colors;
    TexCoord *texcoords;
} Mesh;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

extern void view_load_projection(void);
extern void primitive_apply_pipeline_preset(s32 preset, s32 enabled);
extern void fn_8024E478(u8 type, u8 format, u16 count);
extern void fn_8024E5F0(u8 width, u32 offsets);

static inline void GXPosition3f32(f32 x, f32 y, f32 z)
{
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXColor1u32(u32 color)
{
    GXWGFifo.u32 = color;
}

static inline void GXTexCoord2f32(f32 s, f32 t)
{
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}


static inline void DrawVertexTextured(Vec3 *position, u32 *color, TexCoord *texcoord)
{
    GXPosition3f32(position->x, position->y, position->z);
    GXColor1u32(__rlwinm(*color, 8, 0, 31));
    GXTexCoord2f32(0.00390625f * texcoord->s, 0.00390625f * texcoord->t);
}

static inline void DrawVertex(Vec3 *position, u32 *color)
{
    GXPosition3f32(position->x, position->y, position->z);
    GXColor1u32(__rlwinm(*color, 8, 0, 31));
}

/* Direct-mode line mesh: GXSetLineWidth(7), render preset 0 (textured,
 * flags bit 31) or 4, then by flags: bit 1 = one GX_LINESTRIP through all
 * vertices; bit 0 = GX_LINES spokes from vertex 0 plus the closed outline
 * 1..n-1 -> 1 (texcoord 0 on vertex 0, texcoord 1 everywhere else); else
 * GX_LINES over consecutive pairs. Colours are rotated left 8 bits; s16
 * texcoords are scaled by 1/256. flags bit 6 enables the preset option.
 * The spoke fan keeps vertex 0's position, colour and texcoord in "first"
 * pointers and advances the walkers past it, like the other two cursors. */
void line_mesh_draw(Mesh *mesh, s32 count, u32 flags)
{
    s32 enabled;
    Vec3 *positions;
    u32 *colors;
    Vec3 *first_position;
    TexCoord *texcoords;
    Vec3 *second_position;
    u32 *first_color;
    u32 *second_color;
    s32 i;
    s32 pairs;
    TexCoord *first_texcoord;

    enabled = 0;
    positions = mesh->positions;
    colors = mesh->colors;
    if (flags & 0x40) {
        enabled = 1;
    }
    view_load_projection();
    fn_8024E5F0(7, 0);
    if (flags & 0x80000000) {
        texcoords = mesh->texcoords;
        primitive_apply_pipeline_preset(0, enabled);
        if (flags & 2) {
            fn_8024E478(0xB0, 0, count);
            for (i = 0; i < count; i++) {
                DrawVertexTextured(positions, colors, texcoords);
                positions++;
                colors++;
                texcoords++;
            }
        } else if (flags & 1) {
            first_position = positions;
            first_color = colors;
            first_texcoord = texcoords;
            positions++;
            colors++;
            texcoords++;
            second_position = positions;
            second_color = colors;
            fn_8024E478(0xA8, 0, (count - 1) * 4);
            for (i = count - 2; i > 0; i--) {
                DrawVertexTextured(first_position, first_color, first_texcoord);
                DrawVertexTextured(positions, colors, texcoords);
                DrawVertexTextured(positions, colors, texcoords);
                positions++;
                colors++;
                DrawVertexTextured(positions, colors, texcoords);
            }
            DrawVertexTextured(first_position, first_color, first_texcoord);
            DrawVertexTextured(positions, colors, texcoords);
            DrawVertexTextured(positions, colors, texcoords);
            DrawVertexTextured(second_position, second_color, texcoords);
        } else {
            pairs = count >> 1;
            fn_8024E478(0xA8, 0, count);
            for (i = 0; i < pairs; i++) {
                DrawVertexTextured(&positions[0], &colors[0], &texcoords[0]);
                DrawVertexTextured(&positions[1], &colors[1], &texcoords[1]);
                positions += 2;
                colors += 2;
                texcoords += 2;
            }
        }
    } else {
        primitive_apply_pipeline_preset(4, enabled);
        if (flags & 2) {
            fn_8024E478(0xB0, 0, count);
            for (i = 0; i < count; i++) {
                DrawVertex(positions, colors);
                positions++;
                colors++;
            }
        } else if (flags & 1) {
            first_position = positions;
            first_color = colors;
            positions++;
            colors++;
            second_position = positions;
            second_color = colors;
            fn_8024E478(0xA8, 0, (count - 1) * 4);
            for (i = count - 2; i > 0; i--) {
                DrawVertex(first_position, first_color);
                DrawVertex(positions, colors);
                DrawVertex(positions, colors);
                positions++;
                colors++;
                DrawVertex(positions, colors);
            }
            DrawVertex(first_position, first_color);
            DrawVertex(positions, colors);
            DrawVertex(positions, colors);
            DrawVertex(second_position, second_color);
        } else {
            pairs = count >> 1;
            fn_8024E478(0xA8, 0, count);
            for (i = 0; i < pairs; i++) {
                DrawVertex(&positions[0], &colors[0]);
                DrawVertex(&positions[1], &colors[1]);
                positions += 2;
                colors += 2;
            }
        }
    }
}
