typedef float f32;

extern const f32 lbl_8034D080;

int geometry_directions_parallel(const f32 *a, const f32 *b) {
    f32 length_a = a[3] * a[3] + a[4] * a[4] + a[5] * a[5];
    f32 length_b = b[3] * b[3] + b[4] * b[4] + b[5] * b[5];
    f32 dot = a[3] * b[3] + a[4] * b[4] + a[5] * b[5];
    f32 cosine = (dot * dot) / (length_a * length_b);

    cosine = __fabs(cosine);
    return cosine > lbl_8034D080;
}
