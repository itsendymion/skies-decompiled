typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipDrawRibbonVec3f {
    f32 x;
    f32 y;
    f32 z;
} ShipDrawRibbonVec3f;

typedef struct ShipDrawRibbonVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} ShipDrawRibbonVertex;

extern ShipDrawRibbonVec3f ship_ribbon_direction;

extern void render_matrix_transform_direction(s32 matrix, ShipDrawRibbonVec3f *source, ShipDrawRibbonVec3f *destination);
extern void vector_cross_product(ShipDrawRibbonVec3f *first, ShipDrawRibbonVec3f *second, ShipDrawRibbonVec3f *out);
extern f32 vector_normalise(ShipDrawRibbonVec3f *vector);
extern void primitive_textured_strip_3d(ShipDrawRibbonVertex *vertices, s32 count, s32 mode);

void ship_draw_ribbon(ShipDrawRibbonVec3f *points, s32 count, f32 u0, f32 v0, f32 u1, f32 v1)
{
    ShipDrawRibbonVertex vertices[4];
    ShipDrawRibbonVec3f axis;
    ShipDrawRibbonVec3f start;
    ShipDrawRibbonVec3f end;
    ShipDrawRibbonVec3f delta;
    f32 dx;
    f32 dy;
    f32 sz;
    f32 ez;
    f32 sx;
    f32 sy;
    f32 ex;
    f32 ey;
    f32 dz;
    ShipDrawRibbonVec3f side;
    ShipDrawRibbonVec3f *a;
    ShipDrawRibbonVec3f *b;

    vertices[0].color = vertices[1].color = vertices[2].color = vertices[3].color = 0xFFFFFFFF;
    vertices[0].u = u0;
    vertices[0].v = v0;
    vertices[1].u = u0;
    vertices[1].v = v1;
    vertices[2].u = u1;
    vertices[2].v = v0;
    vertices[3].u = u1;
    vertices[3].v = v1;
    render_matrix_transform_direction(0, &ship_ribbon_direction, &axis);
    count--;
    do {
        sx = points[0].x;
        ex = points[1].x;
        sy = points[0].y;
        ey = points[1].y;
        sz = points[0].z;
        ez = points[1].z;
        dx = ex - sx;
        dy = ey - sy;
        dz = ez - sz;
        start.z = sz;
        start.y = sy;
        start.x = sx;
        end.z = ez;
        end.y = ey;
        end.x = ex;
        delta.z = dz;
        delta.y = dy;
        delta.x = dx;
        points++;
        a = &start;
        b = &end;
        vector_cross_product(&axis, &delta, &side);
        vector_normalise(&side);
        vertices[0].x = a->x - side.x;
        vertices[0].y = a->y + side.y;
        vertices[0].z = a->z + side.z;
        vertices[2].x = a->x + side.x;
        vertices[2].y = a->y - side.y;
        vertices[2].z = a->z - side.z;
        vertices[1].x = b->x - side.x;
        vertices[1].y = b->y + side.y;
        vertices[1].z = b->z + side.z;
        vertices[3].x = b->x + side.x;
        vertices[3].y = b->y - side.y;
        vertices[3].z = b->z - side.z;
        primitive_textured_strip_3d(vertices, 4, 1);
        count--;
    } while (count > 0);
}
