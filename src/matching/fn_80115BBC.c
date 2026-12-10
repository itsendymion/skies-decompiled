typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct CollisionState CollisionState;

typedef struct ThresholdEntry {
    f32 value;
    u8 pad_04[0x1C];
} ThresholdEntry;

extern u16 ship_slide_surface_flags;
extern s8 script_byte_variables[];
extern ThresholdEntry bridge_ship_records[];

extern s32 sky_surface_probe(Vec3 *position, u16 *surface_flags,
                       CollisionState *collision);
extern s32 angle_pitch_of_vector(const Vec3 *vector);
extern s32 angle_difference_wrapped(s32 first, s32 second);
extern f32 math_signed_sqrt(double value);
extern s32 angle_step_toward_scaled(s32 value, s32 current, s32 minimum, s32 maximum);
extern f32 angle_sine_16bit(s32 angle);
extern s32 ship_class_barrier_test(s32 active, Vec3 *position, f32 y,
                       CollisionState *collision);
extern double __fabs(double value);

s32 field_ship_retry_position(Vec3 *position, Vec3 *direction, CollisionState *collision)
{
    f32 vertical_distance;
    Vec3 original_delta;
    Vec3 working;
    Vec3 hit_delta;
    u16 surface_flags;
    Vec3 current;
    s32 hit_angle;
    s32 result;
    s32 attempts;
    s32 current_angle;
    s32 angle_difference;
    f32 hit_length_squared;
    f32 current_length_squared;
    f32 current_length;
    f32 scale;

    current.x = working.x = position->x;
    attempts = 2;
    current.y = working.y = position->y;
    current.z = working.z = position->z;
    do {
        result = sky_surface_probe(&working, &surface_flags, collision);
        if (attempts >= 2 && working.y != current.y) {
            hit_delta.x = working.x - direction->x;
            hit_delta.y = working.y - direction->y;
            hit_delta.z = working.z - direction->z;
            hit_angle = angle_pitch_of_vector(&hit_delta);

            original_delta.x = current.x - direction->x;
            original_delta.y = current.y - direction->y;
            original_delta.z = current.z - direction->z;
            if (current.y != direction->y) {
                current_angle = angle_pitch_of_vector(&original_delta);
            } else {
                current_angle = 0;
            }

            angle_difference = angle_difference_wrapped(current_angle, hit_angle);
            if (angle_difference < 0) {
                angle_difference = -(unsigned int)angle_difference;
            }

            if (angle_difference < 0xf00) {
                current_length_squared =
                    original_delta.x * original_delta.x +
                    original_delta.y * original_delta.y +
                    original_delta.z * original_delta.z;
                hit_length_squared = hit_delta.x * hit_delta.x +
                                     hit_delta.y * hit_delta.y +
                                     hit_delta.z * hit_delta.z;
                if (hit_length_squared > current_length_squared) {
                    current_length = math_signed_sqrt(current_length_squared);
                    scale = current_length /
                            math_signed_sqrt(hit_length_squared);
                    result = 0;
                    current.x = hit_delta.x * scale + direction->x;
                    working.x = current.x;
                    current.y = hit_delta.y * scale + direction->y;
                    working.y = current.y;
                    current.z = hit_delta.z * scale + direction->z;
                    working.z = current.z;
                }
                ship_slide_surface_flags = surface_flags;
            } else {
                result = 0;
                attempts = 1;
            }
        } else {
            attempts = 1;
        }

        if (result != 0) {
            break;
        }
        attempts--;
    } while (attempts > 0);

    if (result != 0) {
        f32 direction_y;
        s32 angle;

        f32 delta_x = position->x - direction->x;
        double distance_y;
        f32 vertical_delta;
        direction_y = direction->y;
        vertical_delta = working.y;
        vertical_delta -= direction_y;
        hit_delta.x = delta_x;
        distance_y = __fabs(vertical_delta);
        hit_delta.y = position->y - direction_y;
        vertical_distance = distance_y;
        hit_delta.z = position->z - direction->z;
        angle = angle_pitch_of_vector(&hit_delta);
        if ((s16)angle < 0) {
            angle = angle_step_toward_scaled(0x4000, -angle, 0x800, 1);
        } else {
            angle = angle_step_toward_scaled(0x4000, angle, 0x800, 1);
        }

        if (vertical_distance >
                bridge_ship_records[(s32)script_byte_variables[6]].value *
                    angle_sine_16bit(angle) ||
            ship_class_barrier_test(1, &working, direction->y, collision) != 0) {
            result = 0;
        }
    }

    position->x = working.x;
    position->y = working.y;
    position->z = working.z;
    return result;
}
