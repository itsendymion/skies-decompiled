typedef signed int s32;
typedef float f32;

typedef struct Fn801D3E58Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn801D3E58Vector;

typedef struct Fn801D3E58Segment {
    Fn801D3E58Vector start;
    Fn801D3E58Vector end;
} Fn801D3E58Segment;

void triangle_edge_segment(
    Fn801D3E58Segment* segment,
    s32 index,
    Fn801D3E58Vector* points) {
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
