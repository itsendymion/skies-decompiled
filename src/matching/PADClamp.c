typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned short u16;

typedef struct PADStatus {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    s8 error;
} PADStatus;

typedef struct PADClampRegion {
    u8 minTrigger;
    u8 maxTrigger;
    s8 minStick;
    s8 maxStick;
    s8 xyStick;
    s8 minSubstick;
    s8 maxSubstick;
    s8 xySubstick;
    s8 radiusStick;
    s8 radiusSubstick;
} PADClampRegion;

static const PADClampRegion ClampRegion = {
    30, 180,
    15, 72, 40,
    15, 59, 31,
    56, 44,
};

extern double __frsqrte(double value);

static inline float sqrtf(float value)
{
    static const double half = 0.5;
    static const double three = 3.0;
    volatile float result;

    if (value > 0.0f) {
        double estimate = __frsqrte((double)value);
        estimate = half * estimate
                   * (three - estimate * estimate * value);
        estimate = half * estimate
                   * (three - estimate * estimate * value);
        estimate = half * estimate
                   * (three - estimate * estimate * value);
        result = (float)(value * estimate);
        return result;
    }
    return value;
}

void fn_8023F91C(s8 *xAddress, s8 *yAddress, s8 radius, s8 minimum)
{
    s32 x = *xAddress;
    s32 y = *yAddress;
    s32 squared;
    s32 length;

    if (-minimum < x && x < minimum) {
        x = 0;
    } else if (0 < x) {
        x -= minimum;
    } else {
        x += minimum;
    }

    if (-minimum < y && y < minimum) {
        y = 0;
    } else if (0 < y) {
        y -= minimum;
    } else {
        y += minimum;
    }

    squared = x * x + y * y;
    if (radius * radius < squared) {
        length = sqrtf(squared);
        x = (x * radius) / length;
        y = (y * radius) / length;
    }

    *xAddress = x;
    *yAddress = y;
}

static inline void ClampTrigger(u8 *trigger, u8 minimum, u8 maximum)
{
    if (*trigger <= minimum) {
        *trigger = 0;
        return;
    }
    if (maximum < *trigger) {
        *trigger = maximum;
    }
    *trigger -= minimum;
}

void fn_8023FAC4(PADStatus *status)
{
    s32 channel;

    for (channel = 0; channel < 4; channel++, status++) {
        if (status->error == 0) {
            fn_8023F91C(&status->stickX, &status->stickY,
                        ClampRegion.radiusStick, ClampRegion.minStick);
            fn_8023F91C(&status->substickX, &status->substickY,
                        ClampRegion.radiusSubstick,
                        ClampRegion.minSubstick);
            ClampTrigger(&status->triggerLeft, ClampRegion.minTrigger,
                         ClampRegion.maxTrigger);
            ClampTrigger(&status->triggerRight, ClampRegion.minTrigger,
                         ClampRegion.maxTrigger);
        }
    }
}
