typedef float f32;
#include "msl_sqrtf.h"

#pragma fp_contract on
f32 math_signed_sqrt(double value)
{
    f32 result;
    if (value < 0.0) {
        result = -sqrtf((f32)-value);
    } else {
        result = sqrtf((f32)value);
    }
    return result;
}
#pragma fp_contract reset
