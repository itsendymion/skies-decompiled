typedef signed short s16;
typedef unsigned char u8;

typedef struct ShipRecordBuildTransformVector {
    u8 pad_00[0x44];
    float x;
    float y;
    float z;
} ShipRecordBuildTransformVector;

typedef struct ShipRecordBuildTransformResource {
    u8 pad_000[0x1C8];
    ShipRecordBuildTransformVector *vector;
} ShipRecordBuildTransformResource;

typedef struct ShipRecordBuildTransformSlot {
    u8 pad_00[0xAC];
    ShipRecordBuildTransformResource *resource;
} ShipRecordBuildTransformSlot;

typedef struct ShipRecordBuildTransformObject {
    u8 pad_000[0xE];
    s16 slot_index;
    u8 pad_010[0x94C];
    u8 transform_state[1];
} ShipRecordBuildTransformObject;

__declspec(section ".sdata") extern ShipRecordBuildTransformSlot *route_owners[];
extern void ship_timed_attachment_update(void *state, float matrix[4][4]);
extern void render_matrix_translate(float matrix[4][4], float x, float y, float z);

void ship_record_build_transform(ShipRecordBuildTransformObject *object, float matrix[4][4])
{
    ShipRecordBuildTransformResource *resource =
        route_owners[object->slot_index]->resource;

    if (resource != 0) {
        ShipRecordBuildTransformVector *vector = resource->vector;

        render_matrix_translate(matrix, vector->x, vector->y, vector->z);
    }

    ship_timed_attachment_update(object->transform_state, matrix);
}
