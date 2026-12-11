typedef signed int s32;
typedef float f32;

typedef struct OscillationAfterStepsCurve {
    f32 damping_00;
    f32 frequency_04;
    f32 position_08;
    f32 velocity_0C;
    f32 step_10;
} OscillationAfterStepsCurve;

extern const f32 lbl_8034C73C;
extern const f32 lbl_8034C740;
extern const double lbl_8034C748;

s32 oscillation_after_steps(const OscillationAfterStepsCurve *curve, s32 count, f32 *value)
{
    s32 result;
    s32 i;
    s32 n;
    f32 accel;
    f32 position;
    f32 velocity;
    f32 previous;
    f32 delta;

    result = 1;
    if (count > 300) {
        return 0;
    }
    i = 0;
    velocity = curve->velocity_0C;
    position = curve->position_08;
    accel = (-curve->damping_00) * velocity - position * (curve->frequency_04 * curve->frequency_04);
    velocity += accel * curve->step_10 / 2.0f;
    position += velocity * curve->step_10;
    for (n = 0; n < count; n++) {
        accel = (-curve->damping_00) * velocity - position * (curve->frequency_04 * curve->frequency_04);
        velocity += accel * curve->step_10;
        position += velocity * curve->step_10;
        if (count > 1 && i == count - 2) {
            previous = -position;
        }
        i++;
    }
    *value = -position;
    if (count != 0) {
        delta = previous - *value;
        if (delta < lbl_8034C740) {
            delta *= lbl_8034C73C;
        }
        if (delta < lbl_8034C748) {
            result = 0;
        }
    }
    return result;
}
