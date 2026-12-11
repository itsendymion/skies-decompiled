typedef signed int s32;
typedef float f32;

typedef struct TriangleEdgeSegmentVector {
    f32 x;
    f32 y;
    f32 z;
} TriangleEdgeSegmentVector;

typedef struct TriangleEdgeSegmentSegment {
    TriangleEdgeSegmentVector start;
    TriangleEdgeSegmentVector end;
} TriangleEdgeSegmentSegment;

void triangle_edge_segment(
    TriangleEdgeSegmentSegment* segment,
    s32 index,
    TriangleEdgeSegmentVector* points) {
    s32 next_index;

    if (index < 0) {
        return;
    }

    next_index = index + 1;
    if (next_index > 2) {
        next_index = 0;
    }

    segment->start = points[index];
    segment->end = points[next_index];
}
