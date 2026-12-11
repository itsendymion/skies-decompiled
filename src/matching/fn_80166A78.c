typedef signed int s32;

typedef struct ActorAngleStepToTargetRates {
    char pad_00[0x14];
    s32 values_14[1];
} ActorAngleStepToTargetRates;

typedef struct ActorAngleStepToTargetData {
    char pad_00[0x68];
    s32 steps_68[0x2A];
    s32 targets_110[1];
} ActorAngleStepToTargetData;

typedef struct ActorAngleStepToTargetSub {
    char pad_00[0x2C];
    ActorAngleStepToTargetRates *rates_2C;
} ActorAngleStepToTargetSub;

typedef struct ActorAngleStepToTargetContext {
    char pad_00[0x08];
    ActorAngleStepToTargetData *data_08;
    char pad_0C[0x54 - 0x0C];
    s32 values_54[0x0C];
    ActorAngleStepToTargetSub *sub_84;
} ActorAngleStepToTargetContext;

typedef struct ActorAngleStepToTargetObject {
    char pad_00[0x1D8];
    ActorAngleStepToTargetContext *context_1D8;
} ActorAngleStepToTargetObject;


static inline s32 abs_value(s32 value)
{
    if (value < 0) {
        value = -value;
    }
    return value;
}

s32 actor_angle_step_to_target(ActorAngleStepToTargetObject *object, s32 index)
{
    ActorAngleStepToTargetContext *context;
    ActorAngleStepToTargetData *data;
    ActorAngleStepToTargetRates *rates;
    s32 delta;
    s32 distance;

    context = object->context_1D8;
    data = context->data_08;
    if (context->sub_84 == 0) {
        return 1;
    }
    if (context->values_54[index] == data->targets_110[index]) {
        return 1;
    }
    if (context->sub_84->rates_2C != 0) {
        rates = context->sub_84->rates_2C;
        delta = data->targets_110[index] - context->values_54[index];
        distance = abs_value(delta);
        if (distance > 0x2D8) {
            rates->values_14[index] += data->steps_68[index];
            context->values_54[index] += data->steps_68[index];
            return 0;
        }
        rates->values_14[index] += delta;
        context->values_54[index] = data->targets_110[index];
    }
    return 1;
}
