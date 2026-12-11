typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ShipCompassDialStepVec3f {
    f32 x;
    f32 y;
    f32 z;
} ShipCompassDialStepVec3f;

typedef f32 Fn8012B308Matrix[4][4];

typedef struct ShipCompassDialStepDial {
    u8 pad_00[4];
    f32 angle_04;
    f32 value_08;
} ShipCompassDialStepDial;

typedef struct ShipCompassDialStepNeedle {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} ShipCompassDialStepNeedle;

typedef struct ShipCompassDialStepSlot {
    ShipCompassDialStepNeedle *needle_00;
} ShipCompassDialStepSlot;

typedef struct ShipCompassDialStepOwner {
    u8 pad_00[0x24];
    ShipCompassDialStepDial *dial_24;
    ShipCompassDialStepSlot *slot_28;
} ShipCompassDialStepOwner;

extern ShipCompassDialStepOwner *ship_status_gauge;

extern void render_matrix_set_identity(Fn8012B308Matrix matrix);
extern void render_matrix_rotate_about_axis(Fn8012B308Matrix matrix, ShipCompassDialStepVec3f *axis, s32 angle);
extern void render_matrix_transform_point(Fn8012B308Matrix matrix, ShipCompassDialStepVec3f *in, ShipCompassDialStepVec3f *out);

void ship_compass_dial_step(s8 step)
{
    Fn8012B308Matrix matrix;
    ShipCompassDialStepVec3f in;
    ShipCompassDialStepVec3f out;
    ShipCompassDialStepVec3f axis;
    ShipCompassDialStepNeedle *needle;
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
