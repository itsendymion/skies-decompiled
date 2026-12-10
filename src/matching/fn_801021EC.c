typedef signed int s32;
typedef double f64;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct RouteObject {
    char pad_00[0x38];
    f32 field_38;
    f32 pad_3C;
    f32 field_40;
} RouteObject;

extern const f32 lbl_80349B34;
extern s32 route_parameter_count_at_least(RouteObject *route, s32 threshold);
extern f32 route_table_value_fraction(RouteObject *route, s32 index);
extern f32 math_signed_reciprocal_sqrt(double value);

#pragma fp_contract on
void falling_object_bounce_velocity(RouteObject *route, Vec3f *input, Vec3f *output) {
    f64 abs_scale;
    f32 dx;
    f32 dz;
    f32 length;
    f32 inverse_length;

    if (output == 0) {
        return;
    }

    output->x = lbl_80349B34;
    output->y = lbl_80349B34;
    output->z = lbl_80349B34;

    if (route_parameter_count_at_least(route, 0xF) != 0 && input != 0) {
        dx = input->x - route->field_38;
        dz = input->z - route->field_40;
        length = (dx * dx) + (dz * dz);
        if (lbl_80349B34 != length) {
            abs_scale = __fabs(route_table_value_fraction(route, 0xB));
            inverse_length = math_signed_reciprocal_sqrt((double)length);
            output->x = dx * ((f32)abs_scale * inverse_length);
            output->y = lbl_80349B34;
            output->z = dz * ((f32)abs_scale * inverse_length);
        }
    }
}
