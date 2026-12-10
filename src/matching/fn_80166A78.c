typedef signed int s32;

typedef struct Fn80166A78Rates {
    char pad_00[0x14];
    s32 values_14[1];
} Fn80166A78Rates;

typedef struct Fn80166A78Data {
    char pad_00[0x68];
    s32 steps_68[0x2A];
    s32 targets_110[1];
} Fn80166A78Data;

typedef struct Fn80166A78Sub {
    char pad_00[0x2C];
    Fn80166A78Rates *rates_2C;
} Fn80166A78Sub;

typedef struct Fn80166A78Context {
    char pad_00[0x08];
    Fn80166A78Data *data_08;
    char pad_0C[0x54 - 0x0C];
    s32 values_54[0x0C];
    Fn80166A78Sub *sub_84;
} Fn80166A78Context;

typedef struct Fn80166A78Object {
    char pad_00[0x1D8];
    Fn80166A78Context *context_1D8;
} Fn80166A78Object;


static inline s32 abs_value(s32 value)
{
    if (value < 0) {
        value = -value;
    }
    return value;
}

s32 actor_angle_step_to_target(Fn80166A78Object *object, s32 index)
{
    Fn80166A78Context *context;
    Fn80166A78Data *data;
    Fn80166A78Rates *rates;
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
