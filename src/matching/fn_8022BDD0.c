typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct Rotation {
    u8 pad_00[0x0C];
    s32 x_0C;
    s32 y_10;
    s32 z_14;
} Rotation;

typedef struct CameraTurnRotationLimitedCamera {
    u8 pad_00[0x08];
    f32 limit_08;
} CameraTurnRotationLimitedCamera;

extern const f32 lbl_8034C6C8;
extern const f32 lbl_8034C6D0;
extern const f32 lbl_8034C6E0;
extern const f32 lbl_8034C718;
extern const f32 lbl_8034C71C;

extern f32 math_fractional_part(f32 value);

#define WRAP_DEGREES(degrees) \
    if ((degrees) >= lbl_8034C718 || (degrees) <= lbl_8034C71C) { \
        (degrees) = (f32)((s32)(degrees) % 360) + math_fractional_part(degrees); \
    }

s32 camera_turn_rotation_limited(Rotation *out, Rotation *current, Rotation *target, CameraTurnRotationLimitedCamera *camera)
{
    f32 wbx;
    f32 wax;
    f32 way;
    f32 wby;
    f32 waz;
    f32 wbz;
    f32 bx;
    f32 by;
    f32 bz;
    f32 ax;
    f32 ay;
    f32 az;
    f32 limit;
    s32 result;

    ax = lbl_8034C6D0 * (f32)(s32)(u16)current->x_0C;
    ay = lbl_8034C6D0 * (f32)(s32)(u16)current->y_10;
    az = lbl_8034C6D0 * (f32)(s32)(u16)current->z_14;
    bx = lbl_8034C6D0 * (f32)(s32)(u16)target->x_0C;
    by = lbl_8034C6D0 * (f32)(s32)(u16)target->y_10;
    bz = lbl_8034C6D0 * (f32)(s32)(u16)target->z_14;
    result = 1;

    /* The wrapped copies double as the per-axis deltas below (x in wbx, y in wax,
     * z in wbz), which is how retail keeps them in the same registers. */
    wbx = bx;
    wax = ax;
    WRAP_DEGREES(wax);
    WRAP_DEGREES(wbx);
    wby = by;
    way = ay;
    wbx = wax - wbx;
    WRAP_DEGREES(way);
    WRAP_DEGREES(wby);
    wbz = bz;
    waz = az;
    wax = way - wby;
    WRAP_DEGREES(waz);
    WRAP_DEGREES(wbz);
    wbz = waz - wbz;

    limit = camera->limit_08;
    if ((f32)__fabs(wbx) > limit) {
        if (wbx > lbl_8034C6E0) {
            ax = bx + limit;
        } else {
            ax = bx - limit;
        }
        result = 0;
    }
    limit = camera->limit_08;
    if ((f32)__fabs(wax) > limit) {
        if (wax > lbl_8034C6E0) {
            ay = by + limit;
        } else {
            ay = by - limit;
        }
        result = 0;
    }
    limit = camera->limit_08;
    if ((f32)__fabs(wbz) > limit) {
        if (wbz > lbl_8034C6E0) {
            az = bz + limit;
        } else {
            az = bz - limit;
        }
        result = 0;
    }

    out->x_0C = (s32)(lbl_8034C6C8 * ax);
    out->y_10 = (s32)(lbl_8034C6C8 * ay);
    out->z_14 = (s32)(lbl_8034C6C8 * az);
    return result;
}
