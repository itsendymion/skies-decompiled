typedef struct Quaternion {
    float x;
    float y;
    float z;
    float w;
} Quaternion;

extern float fn_80262A10(float value);
extern float fn_80262A58(float value);

void fn_802394C4(
    const Quaternion *start,
    const Quaternion *end,
    Quaternion *result,
    float amount)
{
    float start_ratio;
    float end_ratio;
    float direction = 1.0f;
    float cosine = start->x * end->x + start->y * end->y
        + start->z * end->z + start->w * end->w;

    if (cosine < 0.0f) {
        cosine = -cosine;
        direction = -direction;
    }

    if (cosine <= 0.9999899864196777f) {
        float angle = fn_80262A58(cosine);
        float sine = fn_80262A10(angle);

        start_ratio = fn_80262A10((1.0f - amount) * angle) / sine;
        end_ratio = fn_80262A10(amount * angle) / sine;
        direction *= end_ratio;
    } else {
        start_ratio = 1.0f - amount;
        direction *= amount;
    }

    result->x = start_ratio * start->x + direction * end->x;
    result->y = start_ratio * start->y + direction * end->y;
    result->z = start_ratio * start->z + direction * end->z;
    result->w = start_ratio * start->w + direction * end->w;
}
