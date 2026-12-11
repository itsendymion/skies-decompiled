typedef signed char s8;
typedef signed int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} PointInTriangleXzVec3;

typedef struct {
    f32 x;
    f32 z;
} PointInTriangleXzPoint;

typedef struct {
    PointInTriangleXzPoint start;
    PointInTriangleXzPoint end;
    f32 slope;
    f32 offset;
} PointInTriangleXzEdge;

static inline void fn_80060B98_edge(PointInTriangleXzEdge *edge, const PointInTriangleXzVec3 *a, const PointInTriangleXzVec3 *b)
{
    PointInTriangleXzPoint swap;

    edge->start.x = a->x;
    edge->start.z = a->z;
    edge->end.x = b->x;
    edge->end.z = b->z;
    if (a->x > b->x) {
        swap = edge->start;
        edge->start = edge->end;
        edge->end = swap;
    }
    edge->slope = (edge->start.z - edge->end.z) / (edge->start.x - edge->end.x);
    edge->offset = edge->start.z - edge->slope * edge->start.x;
}

static inline f32 fn_80060B98_height(const PointInTriangleXzEdge *edges, s8 index, f32 x)
{
    return x * edges[index].slope + edges[index].offset;
}

s32 point_in_triangle_xz(const PointInTriangleXzVec3 *a, const PointInTriangleXzVec3 *b, const PointInTriangleXzVec3 *c, const PointInTriangleXzVec3 *point)
{
    PointInTriangleXzEdge edges[3];
    PointInTriangleXzEdge *edge;
    s8 i;
    s8 first;
    s8 second;
    f32 upper;
    f32 lower;

    first = -1;
    second = -1;
    fn_80060B98_edge(&edges[0], a, b);
    fn_80060B98_edge(&edges[1], b, c);
    fn_80060B98_edge(&edges[2], c, a);
    edge = edges;
    for (i = 0; i < 3; edge++, i++) {
        if (point->x >= edge->start.x && point->x < edge->end.x) {
            if (first < 0) {
                first = i;
            } else {
                second = i;
                break;
            }
        }
    }
    if (second < 0) {
        return 0;
    }
    lower = fn_80060B98_height(edges, first, point->x);
    upper = fn_80060B98_height(edges, second, point->x);
    if (lower < upper) {
        if (point->z >= lower && point->z < upper) {
            return 1;
        }
    } else {
        if (point->z < lower && point->z >= upper) {
            return 1;
        }
    }
    return 0;
}
