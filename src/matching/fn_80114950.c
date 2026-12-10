typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct CollisionCandidate {
    u8 pad_00[0x24];
    u16 flags_24;
    u8 pad_26[0xA];
    u16 field_30;
} CollisionCandidate;

typedef struct RouteObject {
    u8 pad_00[0x38];
    Vec3 position_38;
    u8 pad_44[0x178];
    void *resource_1BC;
} RouteObject;

typedef struct ThresholdEntry {
    f32 value;
    u8 pad_04[0x1C];
} ThresholdEntry;

extern s8 script_byte_variables[];
extern ThresholdEntry bridge_ship_records[];
extern const f32 lbl_80349DFC;

extern s32 sky_surface_probe(Vec3 *position, void *unused,
                       CollisionCandidate *candidate);
extern s32 ship_class_barrier_test(s32 active, Vec3 *position, f32 y,
                       CollisionCandidate *candidate);
extern u32 collision_list_find_touching(u32 flags, void *resource);
extern double __fabs(double value);

s32 field_ship_may_hold(RouteObject *object)
{
    Vec3 position;
    CollisionCandidate candidate;
    s32 result;

    position.x = object->position_38.x;
    position.y = object->position_38.y;
    position.z = object->position_38.z;
    candidate.field_30 = 4;

    result = sky_surface_probe(&position, 0, &candidate);
    if (result != 0) {
        if (ship_class_barrier_test(1, &object->position_38,
                        object->position_38.y, &candidate) != 0) {
            result = 0;
        } else {
            s8 index = script_byte_variables[6];
            f32 difference = object->position_38.y - position.y;
            f32 distance = __fabs(difference);
            f32 limit = bridge_ship_records[index].value;

            if (distance > limit * lbl_80349DFC) {
                result = 0;
            } else if (collision_list_find_touching(0x4800, object->resource_1BC) != 0) {
                result = 0;
            }
        }
    }

    return result;
}
