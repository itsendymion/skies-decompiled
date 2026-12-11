typedef unsigned short u16;

typedef struct ActorAngleTurnArmValues {
    unsigned char pad_00[20];
    int current[3];
} ActorAngleTurnArmValues;

typedef struct ActorAngleTurnArmValueOwner {
    unsigned char pad_00[44];
    ActorAngleTurnArmValues* values;
} ActorAngleTurnArmValueOwner;

typedef struct ActorAngleTurnArmChannelState {
    unsigned char pad_00[104];
    int step[3];
    unsigned char pad_74[156];
    int position[3];
} ActorAngleTurnArmChannelState;

typedef struct ActorAngleTurnArmRuntime {
    unsigned char pad_00[8];
    ActorAngleTurnArmChannelState* channels;
    unsigned char pad_0C[72];
    int active[3];
    unsigned char pad_60[36];
    ActorAngleTurnArmValueOwner* value_owner;
} ActorAngleTurnArmRuntime;

typedef struct ActorAngleTurnArmSelf {
    unsigned char pad_00[472];
    ActorAngleTurnArmRuntime* runtime;
} ActorAngleTurnArmSelf;

void actor_angle_turn_arm(ActorAngleTurnArmSelf* self, int value, int channel)
{
    ActorAngleTurnArmRuntime* runtime = self->runtime;
    ActorAngleTurnArmValueOwner* value_owner = runtime->value_owner;
    ActorAngleTurnArmChannelState* channels = runtime->channels;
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
