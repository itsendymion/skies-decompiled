typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteActorPickOpenDirectionVector {
    s32 x;
    s32 y;
    s32 z;
} RouteActorPickOpenDirectionVector;

typedef struct RouteActorPickOpenDirectionEntity {
    u8 pad_000[0x164];
    f32 field_164;
    u8 pad_168[0x1C8 - 0x168];
    void *inner_1C8;
} RouteActorPickOpenDirectionEntity;

typedef struct RouteActorPickOpenDirectionVec3f {
    f32 x;
    f32 y;
    f32 z;
} RouteActorPickOpenDirectionVec3f;

extern const f32 lbl_80349A50;

extern s32 game_rand(void);
extern u32 fn_8025A1A4(f32 value);
extern void actor_record_rotation_angles(RouteActorPickOpenDirectionEntity *entity, RouteActorPickOpenDirectionVector *output);

extern s32 route_actor_probe_move(RouteActorPickOpenDirectionEntity *entity, RouteActorPickOpenDirectionVector *angles, RouteActorPickOpenDirectionVec3f *direction);
extern RouteActorPickOpenDirectionVec3f route_actor_move_probe_step;

static inline s32 fn_800F4BE8_probe(RouteActorPickOpenDirectionEntity *entity, RouteActorPickOpenDirectionVector *angles, f32 value)
{
    s32 ok = 0;

    if (entity != 0) {
        route_actor_move_probe_step.z = value;
        if (route_actor_probe_move(entity, angles, &route_actor_move_probe_step)) {
            ok = 1;
        }
    }
    return ok;
}

/* The u16 index width is register-evidenced only (a judgment call,
 * as the field_puzzle_lead_plan_wander helpers). */
static inline void fn_800F4BE8_collect(u8 *slots, u8 *candidates, unsigned short index, u8 tolerance, s32 *count)
{
    u8 *slot = slots;
    s32 i;
    u32 collected;

    if (slots != 0 && candidates != 0) {
        i = 0;
        collected = 0;
        for (; i < 8; i++, slot++) {
            double difference = __fabs((f32)(*slot - index));
            u32 step = fn_8025A1A4((f32)difference) & 7;
            if (step > 4) {
                step = 8 - step;
            }
            if (step <= tolerance) {
                u32 n = collected;
                collected = n + 1;
                candidates[n] = *slot;
            }
        }
    }
    *count = collected & 0xFF;
}

static inline u8 fn_800F4BE8_choose(u8 index, u8 tolerance)
{
    u8 candidates[8];
    u8 slots[8];
    u32 pick;
    u8 picked;
    s32 count;

    slots[0] = 0;
    slots[1] = 1;
    slots[2] = 2;
    slots[3] = 3;
    slots[4] = 4;
    slots[5] = 5;
    slots[6] = 6;
    slots[7] = 7;
    fn_800F4BE8_collect(slots, candidates, index, tolerance, &count);
    picked = 8;
    if (candidates != 0) {
        pick = fn_8025A1A4((f32)((u8)count + 1) * (lbl_80349A50 * (f32)game_rand()));
        if (pick < (u8)count) {
            picked = candidates[pick];
        } else {
            picked = 8;
        }
    }
    return picked;
}

static inline s32 fn_800F4BE8_face(RouteActorPickOpenDirectionEntity *entity, u8 octant)
{
    s32 ok = 0;
    RouteActorPickOpenDirectionVector angles;

    if (entity != 0 && entity->inner_1C8 != 0) {
        actor_record_rotation_angles(entity, &angles);
        angles.y += octant << 13;
        if (fn_800F4BE8_probe(entity, &angles, entity->field_164)) {
            ok = 1;
        }
    }
    return ok;
}

u8 route_actor_pick_open_direction(RouteActorPickOpenDirectionEntity *entity, u8 index, u8 tolerance)
{
    u8 picked;
    u8 result = 8;

    if (entity != 0 && entity->inner_1C8 != 0 && index < 8) {
        picked = fn_800F4BE8_choose(index, tolerance);
        result = picked;
        if (picked != 8 && !fn_800F4BE8_face(entity, picked)) {
            result = 8;
        }
    }
    return result;
}
