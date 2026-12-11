typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;
typedef f32 Mtx44[4][4];

typedef struct ShipCommandWheelLayoutEntity {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} ShipCommandWheelLayoutEntity;

typedef struct ShipCommandWheelLayoutRecord {
    u8 pad_00[0x10];
    f32 angles_10[8];
} ShipCommandWheelLayoutRecord;

typedef struct ShipCommandWheelLayoutOwner {
    u8 pad_00[0x24];
    ShipCommandWheelLayoutRecord *record_24;
    ShipCommandWheelLayoutEntity **entities_28;
} ShipCommandWheelLayoutOwner;

extern ShipCommandWheelLayoutOwner *ship_command_wheel;

extern void render_matrix_set_identity(Mtx44 matrix);
extern void render_matrix_rotate_about_axis(Mtx44 matrix, Vec3f *axis, s32 angle);
extern void render_matrix_transform_point(Mtx44 matrix, Vec3f *input, Vec3f *output);


#define ANGLE(degrees) (182.04445f * (degrees))

#define STORE_ANGLE(index, degrees) \
    angle = ANGLE(degrees); \
    value = (f32)(s32)angle; \
    ship_command_wheel->record_24->angles_10[index] = value

#define STORE_WIDE_ANGLE(index, degrees) \
    angle = ANGLE(degrees); \
    ship_command_wheel->record_24->angles_10[index] = (f32)(s32)(f64)angle

void ship_command_wheel_layout(void)
{
    Mtx44 matrix;
    Vec3f source;
    Vec3f result;
    Vec3f axis;
    s32 i;
    ShipCommandWheelLayoutEntity *entity;
    s32 step;
    s32 k;
    f32 turn;
    f32 angle;
    f32 value;

    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    for (i = 0; i < 8; i++) {
        entity = ship_command_wheel->entities_28[i];
        source.x = 69.0f;
        source.y = -45.0f;
        source.z = 0.0f;
        render_matrix_set_identity(matrix);
        render_matrix_rotate_about_axis(matrix, &axis, (s32)ANGLE(30.0f * (f32)i));
        render_matrix_transform_point(matrix, &source, &result);
        entity->x_14 = 151.0f + (result.x - source.x);
        entity->y_18 = 316.0f + (result.y - source.y);
    }

    STORE_ANGLE(0, 0.0f);
    STORE_ANGLE(1, -180.0f);
    STORE_ANGLE(2, -360.0f);
    STORE_ANGLE(3, -540.0f);
    STORE_ANGLE(4, -720.0f);
    STORE_ANGLE(5, -900.0f);
    STORE_ANGLE(6, -1080.0f);
    STORE_ANGLE(7, -1260.0f);

    turn = ANGLE(30.0f);
    step = -(s32)turn;
    for (k = 0; k < 3; k++) {
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        for (i = 0; i < 8; i++) {
            entity = ship_command_wheel->entities_28[i];
            source.x = (19.0f + entity->x_14) - 102.0f;
            source.y = (19.0f + entity->y_18) - 381.0f;
            source.z = 0.0f;
            render_matrix_set_identity(matrix);
            render_matrix_rotate_about_axis(matrix, &axis, step);
            render_matrix_transform_point(matrix, &source, &result);
            entity->x_14 = 102.0f + (result.x - 19.0f);
            entity->y_18 = 381.0f + (result.y - 19.0f);
        }
        STORE_ANGLE(0, -180.0f);
        STORE_ANGLE(1, -360.0f);
        STORE_ANGLE(2, -540.0f);
        STORE_ANGLE(3, -720.0f);
        STORE_ANGLE(4, -900.0f);
        STORE_ANGLE(5, -1080.0f);
        STORE_ANGLE(6, -1260.0f);
        STORE_WIDE_ANGLE(7, -1440.0f);
    }
}
