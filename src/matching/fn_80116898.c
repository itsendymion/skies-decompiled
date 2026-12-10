typedef float f32;
typedef signed int s32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern f32 stick_history[];
extern const f32 lbl_80349E18;
extern const f32 lbl_80349E38;
extern s32 stick_history_cursor;

void stick_vector_smooth(const Vec3 *in, Vec3 *out) {
    f32 *x_samples;
    f32 *z_samples;
    s32 index;

    out->x = in->x;
    x_samples = stick_history;
    out->y = lbl_80349E18;
    z_samples = x_samples + 1;
    out->z = in->z;

    out->x += x_samples[0];
    out->z += z_samples[0];
    out->x += x_samples[2];
    out->z += z_samples[2];
    out->x += x_samples[4];
    out->z += z_samples[4];
    out->x += x_samples[6];
    out->z += z_samples[6];

    out->x /= lbl_80349E38;
    out->z /= lbl_80349E38;

    index = stick_history_cursor;
    x_samples[index * 2] = in->x;
    z_samples[index * 2] = in->z;
    index++;
    stick_history_cursor = index;
    if (index >= 4) {
        stick_history_cursor = 0;
    }
}
