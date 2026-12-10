typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern const f32 lbl_8034C330;

void bezier_cubic_evaluate(f32 time, f32 duration, const Vec3 *a, const Vec3 *b,
                 const Vec3 *c, const Vec3 *d, Vec3 *out)
{
    f32 delta;
    f32 delta2;
    f32 delta3;
    f32 time_delta;
    f32 time2;
    f32 time2_delta;
    f32 time3;
    f32 weight_b;
    f32 weight_c;
    f32 x;
    f32 y;
    f32 z;
    f32 magnitude;

    delta = duration - time;
    time_delta = time * delta;
    delta2 = delta * delta;
    delta3 = delta * delta2;

    if (time <= lbl_8034C330) {
        out->x = a->x;
        out->y = a->y;
        out->z = a->z;
        return;
    }
    if (time >= duration) {
        out->x = d->x;
        out->y = d->y;
        out->z = d->z;
        return;
    }

    x = a->x * delta3;
    y = a->y * delta3;
    time2 = time * time;
    z = a->z * delta3;
    weight_b = 3.0f * (delta * time_delta);
    time2_delta = time_delta * time;

    x = b->x * weight_b + x;
    y = b->y * weight_b + y;
    z = b->z * weight_b + z;

    weight_c = 3.0f * time2_delta;
    x = c->x * weight_c + x;
    y = c->y * weight_c + y;
    z = c->z * weight_c + z;

    time3 = time * time2;
    x = d->x * time3 + x;
    y = d->y * time3 + y;
    z = d->z * time3 + z;

    if (lbl_8034C330 == duration) {
        out->x = x;
        out->y = y;
        out->z = z;
        return;
    }

    if (x < lbl_8034C330) {
        magnitude = -x;
    } else {
        magnitude = x;
    }
    if (magnitude > 0.01f) {
        x = x / duration / duration / duration;
    } else {
        x = d->x;
    }
    out->x = x;

    if (y < lbl_8034C330) {
        magnitude = -y;
    } else {
        magnitude = y;
    }
    if (magnitude > 0.01f) {
        y = y / duration / duration / duration;
    } else {
        y = d->y;
    }
    out->y = y;

    if (z < lbl_8034C330) {
        magnitude = -z;
    } else {
        magnitude = z;
    }
    if (magnitude > 0.01f) {
        z = z / duration / duration / duration;
    } else {
        z = d->z;
    }
    out->z = z;
}
