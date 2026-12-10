/* Draw a textured or untextured alternating strip or closed line loop. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef union {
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

/* GX FIFO is a hardware write port; every store is observable. */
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

static inline void draw_strip_textured(Mesh *mesh, s32 count, u32 flags)
{
    TexCoord *uv;
    s32 remaining;
    s32 lo;
    s32 hi;
    s32 index;
    s32 n;
    Vec3 *positions;
    u32 *colors;
    TexCoord *texcoords;

    lo = 0;
    positions = mesh->positions;
    colors = mesh->colors;
    remaining = count;
    texcoords = mesh->texcoords;
    hi = count;
    index = lo;
    n = lo;

    view_load_projection();
    primitive_apply_pipeline_preset(0, flags & 0x40);
    fn_8024E478(0x98, 0, count);
    do {
        uv = &texcoords[index];
        GXPosition3f32(positions[index].x, positions[index].y, positions[index].z);
        GXColor1u32(__rlwinm(colors[index], 8, 0, 31));
        GXTexCoord2f32(0.00390625f * uv->s, 0.00390625f * uv->t);
        if (++n & 1) {
            index = --hi;
        } else {
            index = ++lo;
        }
    } while (--remaining > 0);
}

static inline void draw_loop_textured(Mesh *mesh, s32 count, u32 flags)
{
    s32 remaining;
    Vec3 *positions;
    u32 *colors;
    Vec3 *first_position;
    u32 *first_color;
    TexCoord *texcoords;
    TexCoord *first_texcoord;

    positions = mesh->positions;
    remaining = count;
    colors = mesh->colors;
    texcoords = mesh->texcoords;
    first_position = positions;
    first_color = colors;
    first_texcoord = texcoords;

    view_load_projection();
    primitive_apply_pipeline_preset(0, flags & 0x40);
    fn_8024E5F0(7, 0);
    fn_8024E478(0xB0, 0, count + 1);
    do {
        GXPosition3f32(positions->x, positions->y, positions->z);
        positions++;
        GXColor1u32(__rlwinm(*colors, 8, 0, 31));
        colors++;
        GXTexCoord2f32(0.00390625f * texcoords->s, 0.00390625f * texcoords->t);
        texcoords++;
    } while (--remaining > 0);
    GXPosition3f32(first_position->x, first_position->y, first_position->z);
    GXColor1u32(__rlwinm(*first_color, 8, 0, 31));
    GXTexCoord2f32(0.00390625f * first_texcoord->s, 0.00390625f * first_texcoord->t);
}

static inline void draw_strip(Mesh *mesh, s32 count, u32 flags)
{
    s32 hi;
    s32 lo;
    s32 index;
    s32 n;
    Vec3 *positions;
    u32 *colors;

    lo = 0;
    positions = mesh->positions;
    colors = mesh->colors;
    hi = count;
    index = lo;
    n = lo;

    view_load_projection();
    primitive_apply_pipeline_preset(4, flags & 0x40);
    fn_8024E478(0x98, 0, count);
    do {
        GXPosition3f32(positions[index].x, positions[index].y, positions[index].z);
        GXColor1u32(__rlwinm(colors[index], 8, 0, 31));
        if (++n & 1) {
            index = --hi;
        } else {
            index = ++lo;
        }
    } while (--count > 0);
}

static inline void draw_loop(Mesh *mesh, s32 count, u32 flags)
{
    Vec3 *positions;
    u32 *colors;
    Vec3 *first_position;
    u32 *first_color;

    positions = mesh->positions;
    colors = mesh->colors;
    first_position = positions;
    first_color = colors;

    view_load_projection();
    primitive_apply_pipeline_preset(4, flags & 0x40);
    fn_8024E5F0(7, 0);
    fn_8024E478(0xB0, 0, count + 1);
    do {
        GXPosition3f32(positions->x, positions->y, positions->z);
        positions++;
        GXColor1u32(__rlwinm(*colors, 8, 0, 31));
        colors++;
    } while (--count > 0);
    GXPosition3f32(first_position->x, first_position->y, first_position->z);
    GXColor1u32(__rlwinm(*first_color, 8, 0, 31));
}

void line_mesh_draw_strip_or_loop(Mesh *mesh, s32 count, u32 flags)
{
    if (flags & 0x80000000) {
        if (flags & 0x20) {
            draw_strip_textured(mesh, count, flags);
        } else {
            draw_loop_textured(mesh, count, flags);
        }
    } else {
        if (flags & 0x20) {
            draw_strip(mesh, count, flags);
        } else {
            draw_loop(mesh, count, flags);
        }
    }
}
