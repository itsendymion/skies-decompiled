typedef unsigned short u16;

typedef struct Fn80166B2CValues {
    unsigned char pad_00[20];
    int current[3];
} Fn80166B2CValues;

typedef struct Fn80166B2CValueOwner {
    unsigned char pad_00[44];
    Fn80166B2CValues* values;
} Fn80166B2CValueOwner;

typedef struct Fn80166B2CChannelState {
    unsigned char pad_00[104];
    int step[3];
    unsigned char pad_74[156];
    int position[3];
} Fn80166B2CChannelState;

typedef struct Fn80166B2CRuntime {
    unsigned char pad_00[8];
    Fn80166B2CChannelState* channels;
    unsigned char pad_0C[72];
    int active[3];
    unsigned char pad_60[36];
    Fn80166B2CValueOwner* value_owner;
} Fn80166B2CRuntime;

typedef struct Fn80166B2CSelf {
    unsigned char pad_00[472];
    Fn80166B2CRuntime* runtime;
} Fn80166B2CSelf;

void actor_angle_turn_arm(Fn80166B2CSelf* self, int value, int channel)
{
    Fn80166B2CRuntime* runtime = self->runtime;
    Fn80166B2CValueOwner* value_owner = runtime->value_owner;
    Fn80166B2CChannelState* channels = runtime->channels;
    int difference;
    if (value_owner->values == 0) {
        return;
    }

    difference = value - value_owner->values->current[channel];
    value = difference & 0xFFFF;
    if (value > 0x8000) {
        value -= 0x10000;
    }

    runtime->active[channel] = 0;
    channels->position[channel] = value;
    if ((short)value > 0) {
        channels->step[channel] = 728;
    } else if ((short)value < 0) {
        channels->step[channel] = -728;
    }
}
