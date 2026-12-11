typedef signed int s32;

typedef struct ActorAngleDeltaUnwindStepRates {
    char pad_00[0x14];
    s32 values_14[1];
} ActorAngleDeltaUnwindStepRates;

typedef struct ActorAngleDeltaUnwindStepSub {
    char pad_00[0x2C];
    ActorAngleDeltaUnwindStepRates *rates_2C;
} ActorAngleDeltaUnwindStepSub;

typedef struct ActorAngleDeltaUnwindStepContext {
    char pad_00[0x60];
    s32 deltas_60[0x09];
    ActorAngleDeltaUnwindStepSub *sub_84;
} ActorAngleDeltaUnwindStepContext;

typedef struct ActorAngleDeltaUnwindStepObject {
    char pad_00[0x1D8];
    ActorAngleDeltaUnwindStepContext *context_1D8;
} ActorAngleDeltaUnwindStepObject;

s32 actor_angle_delta_unwind_step(ActorAngleDeltaUnwindStepObject *object, s32 index)
{
    ActorAngleDeltaUnwindStepSub *sub;
    ActorAngleDeltaUnwindStepRates *rates;
    s32 delta;
    s32 remaining;
    s32 distance;
    ActorAngleDeltaUnwindStepContext *context;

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
