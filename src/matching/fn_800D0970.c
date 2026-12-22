typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct FieldShipWindSoundEntry {
    f32 value_00;
    s32 field_04;
    s16 sound_08;
    s16 variant_0A;
    s32 field_0C;
    void *objects_10[4];
} FieldShipWindSoundEntry;


typedef struct FieldShipWindSoundOwner {
    u8 pad_00[0x18];
    s16 period_18;
} FieldShipWindSoundOwner;

typedef struct FieldShipWindSoundSound {
    s16 active_00;
    u8 pad_02[2];
    f32 volume_04;
    u8 pad_08[0x20 - 0x08];
    FieldShipWindSoundOwner *owner_20;
    s16 *counter_24;
    s32 timer_28;
} FieldShipWindSoundSound;

typedef struct FieldShipWindSoundState {
    u8 pad_000[0x38];
    Vec3f position_38;
    u8 pad_044[0x5C - 0x44];
    Vec3f motion_5C;
    u8 pad_068[0x104 - 0x68];
    Vec3f previous_104;
    u8 pad_110[0x164 - 0x110];
    f32 speed_164;
    u8 pad_168[0x248 - 0x168];
    void *handle_248;
} FieldShipWindSoundState;

typedef struct FieldShipWindSoundRoute {
    u8 pad_00[6];
    s8 index_06;
} FieldShipWindSoundRoute;


extern u8 script_byte_variables[];
extern const f32 lbl_80349310;
extern const f32 lbl_80349338;
extern const f32 lbl_80349354;
extern const f32 lbl_80349388;
extern const f32 lbl_8034938C;
extern const f32 lbl_80349390;

extern f32 math_signed_sqrt(double value);
extern s32 angle_yaw_of_xz(f32 x, f32 z);
extern s32 angle_difference_wrapped(s32 first, s32 second);
extern void *sound_effect_play(s32 priority, s8 index, s8 variant);
extern s32 sound_handle_is_playing(void *handle);
extern void sound_request_stop_by_id(void *handle);

extern char lbl_802B14D8[];
extern char lbl_802B14E4[];
extern char lbl_802B14F0[];
extern char lbl_802B14FC[];
extern char lbl_802B1508[];
extern char lbl_802B1514[];
extern char lbl_802B1520[];
extern char field_ship_actor_setup_message1[];
extern char field_ship_actor_setup_message2[];

static f32 ship_push_velocity[3] = { 0.0f, 0.0f, 0.0f };
static f32 ship_collision_offset[3] = { 0.0f, 0.0f, 0.0f };
static f32 lbl_802E1130[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
static FieldShipWindSoundEntry bridge_ship_records[17] = {
    { 3.0f, 0x00, -1, -1, 0x46, { 0, 0, 0, 0 } },
    { 3.0f, 0x00, -1, -1, 0x47, { 0, 0, 0, 0 } },
    { 3.0f, 0x00, -1, -1, 0x49, { 0, 0, 0, 0 } },
    { 3.0f, 0x00, -1, -1, 0x4B, { 0, 0, 0, 0 } },
    { 4.0f, 0x00, 5, 5, 0x40, { lbl_802B14D8, 0, 0, 0 } },
    { 4.0f, 0x00, 5, 5, 0x41, { lbl_802B14E4, 0, 0, 0 } },
    { 4.0f, 0x00, 5, 10, 0x42, { lbl_802B14F0, 0, 0, 0 } },
    { 4.0f, 0x04, 5, 5, 0x41, { lbl_802B14E4, 0, 0, 0 } },
    { 4.0f, 0x05, 5, 10, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x0D, 5, 10, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x3F, 5, 10, 0x46, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x3F, 5, 10, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x00, -1, -1, 0x42, { 0, 0, 0, 0 } },
    { 4.0f, 0x3F, 5, 10, 0x42, { lbl_802B1520, 0, 0, 0 } },
    { 4.0f, 0x3F, 5, 10, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x3F, 5, 10, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x3F, 5, 10, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
};
static f32 lbl_802E1374[8][3] = {
    { 16.0f, 16.0f, 0.0f },
    { 16.0f, 16.0f, 32.0f },
    { -16.0f, 16.0f, 32.0f },
    { -16.0f, 16.0f, 0.0f },
    { 16.0f, -16.0f, 0.0f },
    { 16.0f, -16.0f, 32.0f },
    { -16.0f, -16.0f, 32.0f },
    { -16.0f, -16.0f, 0.0f },
};

/* Retail wind test uses separately rounded products and sums. */
#pragma fp_contract off
static inline f32 wind_length_squared(const f32 *wind)
{
    return wind[0] * wind[0] + wind[1] * wind[1] + wind[2] * wind[2];
}
#pragma fp_contract on

static inline f32 length3(f32 x, f32 y, f32 z) { return math_signed_sqrt(x * x + y * y + z * z); }

void field_ship_wind_sound(FieldShipWindSoundState *state, FieldShipWindSoundSound *sound)
{
    f32 target;
    f32 speed;
    f32 dx, dz;
    f32 vx, vz;
    f32 drift;
    s32 difference;
    s16 active;
    FieldShipWindSoundOwner *owner;
    s16 *counter;


    if ((owner = sound->owner_20) == 0 || (counter = sound->counter_24) == 0) {
        return;
    }
    (*counter)++;
    if (owner->period_18 <= *counter) {
        *counter = 0;
    }
    if (lbl_80349354 < state->speed_164) {
        f32 *wind = ship_collision_offset;
        f32 wind_squared = wind_length_squared(wind);
        if (0.0f < wind_squared) {
            target = (-1.0f);
        } else {
            dx = state->position_38.x - state->previous_104.x;
            dz = state->position_38.z - state->previous_104.z;
            vx = state->motion_5C.x + ship_push_velocity[0];
            vz = state->motion_5C.z + ship_push_velocity[2];
            speed = length3(dx, state->position_38.y - state->previous_104.y, dz);
            if (0.0f != vx || 0.0f != vz) {
                s32 heading = angle_yaw_of_xz(dx, dz);
                s32 other = angle_yaw_of_xz(vx, vz);
                difference = angle_difference_wrapped(heading, other);
                if (difference < 0) {
                    difference = (s32)(0U - (u32)difference);
                }
                drift = math_signed_sqrt(vx * vx + vz * vz);
                if (difference > 0x7000) {
                    speed += drift;
                } else {
                    speed -= drift;
                }
            }
            if (speed >= lbl_80349388) {
                target = 0.0f;
            } else {
                target = (-1.0f);
            }
        }
        if (0.0f != target) {
            sound->volume_04 -= lbl_8034938C;
            if ((-1.0f) > sound->volume_04) {
                sound->volume_04 = (-1.0f);
            }
        } else {
            sound->volume_04 = lbl_80349390 + sound->volume_04;
            if (0.0f < sound->volume_04) {
                sound->volume_04 = 0.0f;
            }
        }
    } else {
        sound->volume_04 -= lbl_8034938C;
        if ((-1.0f) > sound->volume_04) {
            sound->volume_04 = (-1.0f);
        }
    }
    if ((-1.0f) < sound->volume_04) {
        active = 1;
    } else {
        active = 0;
    }
    sound->active_00 = active;
    if (sound->active_00 != 0) {
        FieldShipWindSoundEntry *entry = &bridge_ship_records[(s8)script_byte_variables[6]];
        if (entry->sound_08 < 0) {
            return;
        }
        sound->timer_28--;
        if (state->handle_248 == 0) {
            state->handle_248 = sound_effect_play(1, entry->sound_08, entry->variant_0A);
            sound->timer_28 = 0x1E;
        } else if (sound->timer_28 <= 0) {
            sound->timer_28 = 0x1E;
            if (sound_handle_is_playing(state->handle_248) == 0) {
                state->handle_248 = 0;
            }
        }
    } else if (state->handle_248 != 0) {
        sound_request_stop_by_id(state->handle_248);
        state->handle_248 = 0;
    }
}
