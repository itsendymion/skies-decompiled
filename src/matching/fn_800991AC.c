typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct MagnitudeWithSignRecord {
    s16 active;
    s16 delay;
    unsigned char pad_004[0x88];
    f32 velocity_x_8C;
    f32 velocity_y_90;
    f32 height_94;
    unsigned char pad_098[0x14];
    s16 age_AC;
    unsigned char pad_0AE[2];
    f32 growth_B0;
} MagnitudeWithSignRecord;

typedef struct MagnitudeWithSignConfig {
    f32 target_speed;
    f32 angular_rate;
    f32 deceleration;
    f32 lift_rate;
    f32 range;
    unsigned char pad_014[8];
    s16 ramp_duration;
} MagnitudeWithSignConfig;

extern MagnitudeWithSignConfig *effect_transition_scatter_params;

extern double fn_802629B0(double y, double x);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);

/* |magnitude| carrying the sign of direction; zero when direction is zero.
 * The single-precision copy keeps a literal magnitude in the f32 constant pool. */
static inline f32 fn_800991AC_signed(f32 magnitude, f32 direction)
{
    f32 value = magnitude;
    double absolute = __fabs(value);
    f32 result = (f32)absolute;

    if (direction < 0.0f) {
        result = -result;
    }
    if (direction == 0.0f) {
        result = 0.0f;
    }
    return result;
}

void magnitude_with_sign(MagnitudeWithSignRecord *record, s32 count)
{
    f32 target_speed = effect_transition_scatter_params->target_speed;
    f32 angular_rate = effect_transition_scatter_params->angular_rate;
    f32 deceleration = effect_transition_scatter_params->deceleration;
    f32 lift_rate = effect_transition_scatter_params->lift_rate;
    f32 range = effect_transition_scatter_params->range;
    s32 angle_index;
    s32 i;
    s32 ramp_duration = effect_transition_scatter_params->ramp_duration;

    for (i = 0; i < count; i++, record++) {
        if (record->delay > 0) {
            record->delay--;
        } else if (record->active != 0) {
            s32 quantized_angle = (s32)(10430.381f * (f32)fn_802629B0(record->velocity_y_90, record->velocity_x_8C));
            f32 angle = (f32)quantized_angle;
            f32 speed = record->velocity_x_8C / angle_cosine_16bit((s32)(f32)quantized_angle);
            f32 difference;
            f32 weight;
            f32 weight2;
            f32 weight4;
            f32 weight8;
            f32 adjusted;
            f32 lift_sign;

            speed *= 1.0f + record->growth_B0;
            difference = speed - target_speed;
            weight = (range - (f32)__fabs(difference)) / range;
            weight2 = weight * weight;
            weight4 = weight2 * weight2;
            weight8 = weight4 * weight4;
            if (record->age_AC < ramp_duration) {
                weight2 = weight2 * (f32)record->age_AC / (f32)ramp_duration;
                weight8 = weight8 * (f32)record->age_AC / (f32)ramp_duration;
                record->age_AC++;
            }
            if (difference >= 0.0f) {
                adjusted = speed - deceleration * weight2;
                if (adjusted < target_speed) {
                    adjusted = target_speed;
                }
            } else {
                adjusted = speed;
            }
            angle += angular_rate * weight2;
            angle_index = (s32)angle;
            record->velocity_x_8C = adjusted * angle_cosine_16bit(angle_index);
            record->velocity_y_90 = adjusted * angle_sine_16bit(angle_index);
            lift_sign = fn_800991AC_signed(0.0f, lift_rate);
            record->height_94 += lift_rate * weight8 + lift_sign;
        }
    }
}
