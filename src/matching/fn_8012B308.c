typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3f8012B308 {
    f32 x;
    f32 y;
    f32 z;
} Vec3f8012B308;

typedef f32 Fn8012B308Matrix[4][4];

typedef struct Fn8012B308Dial {
    u8 pad_00[4];
    f32 angle_04;
    f32 value_08;
} Fn8012B308Dial;

typedef struct Fn8012B308Needle {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} Fn8012B308Needle;

typedef struct Fn8012B308Slot {
    Fn8012B308Needle *needle_00;
} Fn8012B308Slot;

typedef struct Fn8012B308Owner {
    u8 pad_00[0x24];
    Fn8012B308Dial *dial_24;
    Fn8012B308Slot *slot_28;
} Fn8012B308Owner;

extern Fn8012B308Owner *ship_status_gauge;

extern void render_matrix_set_identity(Fn8012B308Matrix matrix);
extern void render_matrix_rotate_about_axis(Fn8012B308Matrix matrix, Vec3f8012B308 *axis, s32 angle);
extern void render_matrix_transform_point(Fn8012B308Matrix matrix, Vec3f8012B308 *in, Vec3f8012B308 *out);

void ship_compass_dial_step(s8 step)
{
    Fn8012B308Matrix matrix;
    Vec3f8012B308 in;
    Vec3f8012B308 out;
    Vec3f8012B308 axis;
    Fn8012B308Needle *needle;
    f32 angle;

    angle = (-43.5f * (f32)step) / 3.0f;
    ship_status_gauge->dial_24->angle_04 += angle;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    needle = ship_status_gauge->slot_28->needle_00;
    in.x = (19.0f + needle->x_14) - 51.0f;
    in.y = (19.0f + needle->y_18) - 57.0f;
    in.z = 0.0f;
    render_matrix_set_identity(matrix);
    render_matrix_rotate_about_axis(matrix, &axis, (s32)(182.04444885253906f * angle));
    render_matrix_transform_point(matrix, &in, &out);
    needle->x_14 = 51.0f + (out.x - 19.0f);
    needle->y_18 = 57.0f + (out.y - 19.0f);
    ship_status_gauge->dial_24->value_08 =
        (f32)(s32)(182.04444885253906f * (-40.46666717529297f + ship_status_gauge->dial_24->angle_04));
}
