typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn8014F99CVector {
    u8 pad_00[0x44];
    float x;
    float y;
    float z;
} Fn8014F99CVector;

typedef struct Fn8014F99CResource {
    u8 pad_000[0x1C8];
    Fn8014F99CVector *vector;
} Fn8014F99CResource;

typedef struct Fn8014F99CSlot {
    u8 pad_00[0xAC];
    Fn8014F99CResource *resource;
} Fn8014F99CSlot;

typedef struct Fn8014F99CObject {
    u8 pad_000[0xE];
    s16 slot_index;
    u8 pad_010[0x94C];
    u8 transform_state[1];
} Fn8014F99CObject;

__declspec(section ".sdata") extern Fn8014F99CSlot *route_owners[];
extern void ship_timed_attachment_update(void *state, float matrix[4][4]);
extern void render_matrix_translate(float matrix[4][4], float x, float y, float z);

void ship_record_build_transform(Fn8014F99CObject *object, float matrix[4][4])
{
    Fn8014F99CResource *resource =
        route_owners[object->slot_index]->resource;

    if (resource != 0) {
        Fn8014F99CVector *vector = resource->vector;

        render_matrix_translate(matrix, vector->x, vector->y, vector->z);
    }

    ship_timed_attachment_update(object->transform_state, matrix);
}
