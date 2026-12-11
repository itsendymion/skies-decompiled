typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ShipCameraClampParameterBanksParams {
    s32 phase_00;
    u8 pad_04[0x30];
    f32 values_34[2][12];
    f32 limits_94[2][2][12];
} ShipCameraClampParameterBanksParams;

static inline void clamp_parameters(f32 *value, f32 *lower, f32 *upper)
{
    int i;

    for (i = 0; i < 12;) {
        *value = *value > *lower ? *value : *lower;
        *value = *value < *upper ? *value : *upper;
        i++;
        value++;
        lower++;
        upper++;
    }
}

/* Clamps the first parameter bank (and, when requested, the second) into its lower/upper limits and keeps
 * the phase word in 0..1. */
static inline void clamp_parameter_banks(ShipCameraClampParameterBanksParams *params, int update_second)
{
    {
        f32 *value = params->values_34[0];
        f32 *lower = params->limits_94[0][0];
        f32 *upper = params->limits_94[0][1];

        clamp_parameters(value, lower, upper);
    }
    if (!update_second) {
        return;
    }
    {
        f32 *value = params->values_34[1];
        f32 *lower = params->limits_94[1][0];
        f32 *upper = params->limits_94[1][1];

        clamp_parameters(value, lower, upper);
    }
    if (params->phase_00 >= 2) {
        params->phase_00 = 0;
    }
    if (params->phase_00 < 0) {
        params->phase_00 = 1;
    }
}

void ship_camera_clamp_parameter_banks(ShipCameraClampParameterBanksParams *params, int update_second)
{
    clamp_parameter_banks(params, update_second);
}
