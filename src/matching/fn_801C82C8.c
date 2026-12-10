typedef signed short s16;
typedef struct Vec3 { float x; float y; float z; } Vec3;
typedef struct Face { s16 index[4]; } Face;

extern const float lbl_8034BC28;

int point_in_quad_xy(float x, float y, const Face *face, const Vec3 *vertices)
{
    float by;
    float bx;
    float cy;
    float cx;
    float ax;
    float ay;
    float dx;
    float dy;
    float p;
    float q;

    {
        float vx = vertices[face->index[0]].x;
        float vy = vertices[face->index[0]].y;
        ax = vx - x;
        ay = vy - y;
    }
    bx = vertices[face->index[1]].x - x;
    by = vertices[face->index[1]].y - y;

    if (lbl_8034BC28 > by * ax - ay * bx) {
        return 0;
    }
    cx = vertices[face->index[2]].x - x;
    cy = vertices[face->index[2]].y - y;
    if (lbl_8034BC28 > cy * bx - by * cx) {
        return 0;
    }
    dx = vertices[face->index[3]].x - x;
    dy = vertices[face->index[3]].y - y;
    p = cy * dx;
    q = dy * cx;
    if (lbl_8034BC28 > q - p) {
        return 0;
    }
    return !(lbl_8034BC28 > ay * dx - dy * ax);
}
