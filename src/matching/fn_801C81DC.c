typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Face801C81DC {
    s16 index[4];
} Face801C81DC;

typedef struct Vec3f801C81DC {
    f32 x;
    f32 y;
    f32 z;
} Vec3f801C81DC;

extern const f32 lbl_8034BC28;

s32 face_point_in_triangle(f32 x, f32 y, const Face801C81DC *face, const Vec3f801C81DC *vertices)
{
    const Vec3f801C81DC *a = &vertices[face->index[0]];
    const Vec3f801C81DC *b = &vertices[face->index[1]];
    const Vec3f801C81DC *c;
    const Vec3f801C81DC *d;
    f32 bz;
    f32 by;
    f32 cz;
    f32 cy;
    f32 ay;
    f32 az;
    f32 dy;
    f32 dz;
    f32 p;
    f32 q;

    az = a->z - y;
    ay = a->y - x;
    by = b->y - x;
    bz = b->z - y;

    if (lbl_8034BC28 > bz * ay - az * by) {
        return 0;
    }
    c = &vertices[face->index[2]];
    cy = c->y - x;
    cz = c->z - y;
    if (lbl_8034BC28 > cz * by - bz * cy) {
        return 0;
    }
    d = &vertices[face->index[3]];
    dy = d->y - x;
    dz = d->z - y;
    p = cz * dy;
    q = dz * cy;
    if (lbl_8034BC28 > q - p) {
        return 0;
    }
    return !(lbl_8034BC28 > az * dy - dz * ay);
}
