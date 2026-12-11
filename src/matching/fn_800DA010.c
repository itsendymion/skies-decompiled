typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct WorldDomeRippleSpawnShip {
    u8 pad_00[0x38];
    f32 position_38[3];
} WorldDomeRippleSpawnShip;

typedef struct WorldDomeRippleSpawnGlobals {
    u8 pad_00[0xC8];
    u32 flags_C8;
    u8 pad_CC[0x70];
    u32 flags_13C;
} WorldDomeRippleSpawnGlobals;

typedef struct WorldDomeRippleSpawnPayload {
    void *owner_00;
    s32 first_04;
    s32 countdown_08;
    s32 list_0C[0x25];
    s32 count_A0;
} WorldDomeRippleSpawnPayload;

typedef struct WorldDomeRippleSpawnTask {
    u8 pad_00[0x24];
    WorldDomeRippleSpawnPayload *payload_24;
    u8 pad_28[0x18];
    WorldDomeRippleSpawnPayload payload_40;
} WorldDomeRippleSpawnTask;

extern void *world_ambience_task;
extern WorldDomeRippleSpawnShip *player_actor;
extern WorldDomeRippleSpawnGlobals event_flag_bits;

extern void sound_effect_play(s32 first, s32 second, s32 third);
extern double fn_802629B0(double y, double x);
extern f32 math_signed_sqrt(double value);
extern f32 angle_cosine_16bit(s32 angle);
extern WorldDomeRippleSpawnTask *task_create_payload_after_parent(void *parent, void *callback, s32 payload_size);
extern void world_dome_ripple_task(WorldDomeRippleSpawnTask *task);

static inline s32 fn_800DA010_ring_first(s32 ring)
{
    s32 i;
    s32 sum;

    if (ring == 0) {
        return 0;
    }
    sum = 1;
    for (i = 1; i < ring; i++) {
        sum += i * 6;
    }
    return sum;
}

static inline s32 fn_800DA010_ring_last(s32 ring)
{
    s32 i;
    s32 sum;

    if (ring == 0) {
        return 0;
    }
    sum = 0;
    for (i = 1; i <= ring; i++) {
        sum += i * 6;
    }
    return sum;
}

void world_dome_ripple_spawn(void *owner)
{
    WorldDomeRippleSpawnTask *task;
    f32 dx;
    f32 scale;
    f32 dy;
    f32 height;
    f32 distance;
    s32 cell;
    s32 angle;
    s32 ring;
    s32 step;
    s32 span;
    s32 steps;
    s32 zero;

    if (world_ambience_task == 0) {
        return;
    }
    event_flag_bits.flags_C8 |= 8;
    if (event_flag_bits.flags_13C & 0x200) {
        return;
    }
    sound_effect_play(8, 5, 0xB);

    dy = player_actor->position_38[2] - 600.0f;
    dx = player_actor->position_38[0] - 1800.0f;
    height = 40.0f + player_actor->position_38[1];

    zero = 0;
    if (dy == 0.0f && dx == 0.0f) {
        zero = 1;
    }
    if (zero) {
        angle = 0;
    } else {
        angle = (s32)(10430.378f * (f32)fn_802629B0(dx, dy));
    }

    distance = math_signed_sqrt(dx * dx + dy * dy);
    if (distance < 430.0f) {
        for (ring = 0, step = 0; ring < 12; ring++) {
            if (distance < 37.5f) {
                break;
            }
            distance -= 70.0f * angle_cosine_16bit(step);
            step += 0x555;
        }
    } else if (height < 270.0f) {
        ring = 12;
        do {
            if (height < 37.5f) {
                break;
            }
            scale = 54.0f;
            scale *= angle_cosine_16bit((11 - ring) * 0x555);
            height -= scale;
        } while (--ring > 0);
    } else {
        ring = 7;
    }

    span = 1;
    if (ring * 6 >= 1) {
        span = ring * 6;
    }
    if (angle > 0) {
        steps = (s32)((f32)angle / 65536.0f * (f32)span);
    } else {
        steps = (s32)((f32)(angle + 0x10000) / 65536.0f * (f32)span);
    }

    cell = fn_800DA010_ring_first(ring);
    while (steps > 0) {
        cell = (cell == fn_800DA010_ring_last(ring)) ? fn_800DA010_ring_first(ring) : cell + 1;
        steps--;
    }

    task = task_create_payload_after_parent(world_ambience_task, world_dome_ripple_task, 0xA8);
    if (task != 0) {
        task->payload_24 = &task->payload_40;
        task->payload_24->owner_00 = owner;
        task->payload_24->first_04 = cell;
        task->payload_24->countdown_08 = 3;
    }
}
