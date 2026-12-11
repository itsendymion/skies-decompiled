typedef float f32;
typedef unsigned char u8;
typedef unsigned short u16;

extern const f32 lbl_8034C73C;
extern const f32 lbl_8034C740;

typedef struct ChunkEditTestVertexBandsPoint {
    f32 x;
    f32 y;
    f32 z;
} ChunkEditTestVertexBandsPoint;

typedef struct ChunkEditTestVertexBandsObject {
    f32 x;
    u8 pad_04[4];
    f32 z;
    u8 pad_0C[12];
    f32 lower;
    f32 upper;
    ChunkEditTestVertexBandsPoint* points;
    u8 pad_24[12];
    f32 y_lower;
    f32 y_upper;
    f32 x_limit;
    f32 z_limit;
} ChunkEditTestVertexBandsObject;

int chunk_edit_test_vertex_bands(ChunkEditTestVertexBandsObject* object, int index, f32 value) {
    int result = 1;

    if (value < object->lower || value > object->upper) {
        result = 0;
    }
    if (object->points != 0) {
        if (object->y_lower != object->y_upper) {
            if (object->y_lower > object->points[(u16)index].y ||
                object->y_upper < object->points[(u16)index].y) {
                result = 0;
            }
        }
        if (object->x_limit != object->z_limit) {
            f32 difference = object->x - object->points[(u16)index].x;
            if (difference < 0.0f) {
                difference = lbl_8034C73C * difference;
            }
            if (difference > object->x_limit) {
                result = 0;
            }
            difference = object->z - object->points[(u16)index].z;
            if (difference < 0.0f) {
                difference = lbl_8034C73C * difference;
            }
            if (difference > object->z_limit) {
                result = 0;
            }
        }
    }
    return result;
}
