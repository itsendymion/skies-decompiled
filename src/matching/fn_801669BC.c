typedef signed int s32;

typedef struct Fn801669BCRates {
    char pad_00[0x14];
    s32 values_14[1];
} Fn801669BCRates;

typedef struct Fn801669BCSub {
    char pad_00[0x2C];
    Fn801669BCRates *rates_2C;
} Fn801669BCSub;

typedef struct Fn801669BCContext {
    char pad_00[0x60];
    s32 deltas_60[0x09];
    Fn801669BCSub *sub_84;
} Fn801669BCContext;

typedef struct Fn801669BCObject {
    char pad_00[0x1D8];
    Fn801669BCContext *context_1D8;
} Fn801669BCObject;

s32 actor_angle_delta_unwind_step(Fn801669BCObject *object, s32 index)
{
    Fn801669BCSub *sub;
    Fn801669BCRates *rates;
    s32 delta;
    s32 remaining;
    s32 distance;
    Fn801669BCContext *context;

    context = object->context_1D8;
    sub = context->sub_84;

    if (sub == 0) {
        return 1;
    }
    if (sub->rates_2C != 0) {
        rates = sub->rates_2C;
        delta = context->deltas_60[index];
        if (delta == 0) {
            return 0;
        }
        if (delta > 0) {
            context->deltas_60[index] = delta - 0x2D8;
            rates->values_14[index] -= 0x2D8;
        } else {
            context->deltas_60[index] = delta + 0x2D8;
            rates->values_14[index] += 0x2D8;
        }
        remaining = context->deltas_60[index];
        distance = remaining;
        if (remaining < 0) {
            distance = -remaining;
        }
        if (distance < 0x2D8) {
            rates->values_14[index] -= remaining;
            context->deltas_60[index] = 0;
            return 0;
        }
    }
    return 1;
}
