typedef float f32;

typedef struct Fn80120A50Vec {
    f32 x;
    f32 y;
    f32 z;
} Fn80120A50Vec;

/* Vec3 lerp: out = start + (end - start) * t, one fused multiply-add per
   component (z, y, x). All inputs are read first, so out may alias an input. */
#pragma fp_contract on
void vec3_lerp_points(Fn80120A50Vec *out, f32 t, Fn80120A50Vec *start, Fn80120A50Vec *end) {
    f32 start_z = start->z;
    f32 end_z = end->z;
    f32 start_x = start->x;
    f32 start_y = start->y;
    f32 end_y = end->y;
    f32 end_x = end->x;

    out->z = start_z + (end_z - start_z) * t;
    out->y = start_y + (end_y - start_y) * t;
    out->x = start_x + (end_x - start_x) * t;
}
#pragma fp_contract reset
