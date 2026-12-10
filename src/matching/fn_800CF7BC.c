typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern const f32 lbl_8034934C;
extern f32 math_signed_sqrt(double value);

#pragma fp_contract on

void push_vector_add_capped(Vec3f *out, const Vec3f *add, f32 magnitude) {
    f32 x = out->x + add->x;
    f32 y = out->y + add->y;
    f32 z = out->z + add->z;
    f32 out_squared = out->x * out->x + out->y * out->y + out->z * out->z;
    f32 sum_squared = x * x + y * y + z * z;

    if (out_squared > sum_squared) {
        out->x = x;
        out->y = y;
        out->z = z;
    } else if (lbl_8034934C < magnitude * magnitude) {
        if (sum_squared < magnitude * magnitude) {
            out->x = x;
            out->y = y;
            out->z = z;
        } else {
            f32 scale = magnitude / math_signed_sqrt(sum_squared);
            out->x = x * scale;
            out->y = y * scale;
            out->z = z * scale;
        }
    }
}

#pragma fp_contract reset
