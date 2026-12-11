typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ActorLookAnglesClampChannels {
    u8 pad_00[0x44];
    s32 base_44[3];
    u8 pad_50[0x18];
    s32 speed_68[3];
    u8 pad_74[0x9C];
    s32 angle_110[3];
} ActorLookAnglesClampChannels;

typedef struct ActorLookAnglesClampValues {
    u8 pad_00[0x14];
    s32 offset_14[3];
} ActorLookAnglesClampValues;

typedef struct ActorLookAnglesClampOwner {
    u8 pad_00[0x2C];
    ActorLookAnglesClampValues *values_2C;
} ActorLookAnglesClampOwner;

typedef struct ActorLookAnglesClampRuntime {
    u8 pad_00[0x8];
    ActorLookAnglesClampChannels *channels_08;
    u8 pad_0C[0x48];
    s32 velocity_54[3];
    u8 pad_60[0x24];
    ActorLookAnglesClampOwner *owner_84;
} ActorLookAnglesClampRuntime;

typedef struct ActorLookAnglesClampSelf {
    u8 pad_000[0x1D8];
    ActorLookAnglesClampRuntime *runtime_1D8;
} ActorLookAnglesClampSelf;

extern void *player_actor;
extern const f32 lbl_8034AAFC;

static inline void clamp_angles(ActorLookAnglesClampRuntime *runtime, ActorLookAnglesClampChannels *channels, ActorLookAnglesClampValues *values, s32 *angles, s32 *limits)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        s32 lower;
        s32 upper;

        angles[i] = (angles[i] - channels->base_44[i] - values->offset_14[i]) & 0xFFFF;
        if (angles[i] > 0x8000) {
            angles[i] -= 0x10000;
        }
        if (values->offset_14[i] + angles[i] < (lower = (s32)(lbl_8034AAFC * -limits[i]))) {
            angles[i] = lower - values->offset_14[i];
        }
        if (values->offset_14[i] + angles[i] > (upper = (s32)(lbl_8034AAFC * limits[i]))) {
            angles[i] = upper - values->offset_14[i];
        }
        runtime->velocity_54[i] = 0;
        channels->angle_110[i] = angles[i];
        channels->speed_68[i] = (s16)angles[i] > 0 ? 728 : -728;
    }
}

s32 actor_look_angles_clamp(ActorLookAnglesClampSelf *self, s32 *angles)
{
    s32 limits[3] = {90, 60, 30};
    ActorLookAnglesClampRuntime *runtime;
    ActorLookAnglesClampOwner *owner;
    ActorLookAnglesClampChannels *channels;

    if (player_actor == 0) {
        return 0;
    }
    runtime = self->runtime_1D8;
    channels = runtime->channels_08;
    owner = runtime->owner_84;
    if (owner == 0) {
        return 0;
    }
    if (owner->values_2C != 0) {
        clamp_angles(runtime, channels, owner->values_2C, angles, limits);
        return 1;
    }
    return 0;
}
