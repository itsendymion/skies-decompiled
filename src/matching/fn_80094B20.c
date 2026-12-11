typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;
typedef double f64;

typedef struct CameraInputStepGroundVec {
    f32 x;
    f32 y;
    f32 z;
} CameraInputStepGroundVec;

typedef struct CameraInputStepGroundQuery {
    CameraInputStepGroundVec position;
    f32 value;
    s16 valid;
    u16 flags;
} CameraInputStepGroundQuery;

typedef struct CameraInputStepGroundObject {
    u8 pad_00[2];
    s16 flags_02;
    u8 pad_04[0x0C];
    f32 field_10;
    u8 pad_14[0x60];
    void *transform_74;
    u8 pad_78[0x78];
    f32 position_x_f0;
    f32 position_y_f4;
    f32 position_z_f8;
    u8 pad_fc[4];
    s32 input_100;
    s32 output_104;
} CameraInputStepGroundObject;

extern const f32 lbl_80348B58;
extern const f32 lbl_80348B94;
extern const f32 lbl_80348BB4;

extern void matrix_transform_point(CameraInputStepGroundVec *destination,
                        const CameraInputStepGroundVec *source, const void *transform);
extern s32 ground_heights_below(s32 selector, CameraInputStepGroundQuery *query, s32 count);
extern double fn_802629B0(f32 y, f64 x);

void camera_input_step_ground(CameraInputStepGroundObject *object) {
    CameraInputStepGroundQuery query;

    if ((object->flags_02 & 2) == 0) {
        object->output_104 = object->input_100;
        return;
    }

    query.position.x = lbl_80348B58;
    query.position.y = lbl_80348B58;
    query.position.z = lbl_80348BB4;
    matrix_transform_point(&query.position, &query.position, object->transform_74);
    query.position.x += object->position_x_f0;
    query.position.y += object->position_y_f4;
    query.position.z += object->position_z_f8;

    if (ground_heights_below(0, &query, 1) != 0 &&
        query.valid != 0 &&
        (query.flags & 0x1800) != 0x1800) {
        f32 angle;

        angle = (f32)fn_802629B0(query.value - object->field_10, 6.0);
        object->output_104 = object->input_100 +
                             (s32)(lbl_80348B94 * angle) / 3;
    }
}
