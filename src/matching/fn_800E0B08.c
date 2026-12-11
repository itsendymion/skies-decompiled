typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    char pad_00[0x4];
    u32 field_04;
} RouteThresholdCompareOwnController;

typedef struct {
    char pad_00[0x1c8];
    RouteThresholdCompareOwnController *field_1c8;
} RouteThresholdCompareOwnRecord;

extern s32 route_has_controller(RouteThresholdCompareOwnRecord *arg0);

/* Applies the route_threshold_compare threshold compare to the route's own id
   (controller +0x04): tens digit against threshold, strict above id 23000. */
int route_threshold_compare_own(RouteThresholdCompareOwnRecord *arg0, int threshold) {
    int digit;
    int direction;
    int inRange;
    int result;
    u32 value;

    digit = -1;
    if (route_has_controller(arg0) != 0) {
        digit = -1;
        inRange = 0;
        value = arg0->field_1c8->field_04;
        /* Route-gate ids are 20000..28598. */
        if (value >= 0x4e20U && value < 0x6fb7U) {
            inRange = 1;
        }
        if (inRange != 0) {
            /* Tens digit of the id. */
            digit = (s32)((value % 100U) / 10U);
        }
    }

    direction = -1;
    if (route_has_controller(arg0) != 0) {
        direction = -1;
        inRange = 0;
        value = arg0->field_1c8->field_04;
        if (value >= 0x4e20U && value < 0x6fb7U) {
            inRange = 1;
        }
        if (inRange != 0) {
            /* 0x59D8 = 23000: the direction pivot. */
            direction = value >= 0x59d8U;
        }
    }

    result = 0;
    if (digit > 0) {
        if ((direction == 0 && digit >= threshold) || (direction == 1 && digit > threshold)) {
            result = 1;
        }
    }

    return result;
}
