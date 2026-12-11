typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteActorPickOpenDirectionAdjacentVector {
    s32 x;
    s32 y;
    s32 z;
} RouteActorPickOpenDirectionAdjacentVector;

typedef struct RouteActorPickOpenDirectionAdjacentEntity {
    u8 pad_000[0x164];
    f32 field_164;
    u8 pad_168[0x1C8 - 0x168];
    void *inner_1C8;
} RouteActorPickOpenDirectionAdjacentEntity;

typedef struct RouteActorPickOpenDirectionAdjacentVec3f {
    f32 x;
    f32 y;
    f32 z;
} RouteActorPickOpenDirectionAdjacentVec3f;

extern const f32 lbl_80349A50;
extern const f32 lbl_80349A60;

extern s32 game_rand(void);
extern u32 fn_8025A1A4(f32 value);
extern void actor_record_rotation_angles(RouteActorPickOpenDirectionAdjacentEntity *entity, RouteActorPickOpenDirectionAdjacentVector *output);
extern s32 route_actor_probe_move(RouteActorPickOpenDirectionAdjacentEntity *entity, RouteActorPickOpenDirectionAdjacentVector *angles, RouteActorPickOpenDirectionAdjacentVec3f *direction);
extern RouteActorPickOpenDirectionAdjacentVec3f route_actor_move_probe_step;

static inline s32 fn_800F4E08_probe(RouteActorPickOpenDirectionAdjacentEntity *entity, RouteActorPickOpenDirectionAdjacentVector *angles, f32 value)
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
static inline void fn_800F4E08_collect(u8 *slots, u8 *candidates, unsigned short index, s32 *count)
{
    u8 *slot = slots;
    s32 i;
    u32 collected;

    *count = 8;
    if (lbl_80349A50 * (f32)game_rand() < lbl_80349A60) {
        if (slots != 0 && candidates != 0) {
            i = 0;
            collected = 0;
            for (; i < 8; i++, slot++) {
                double difference = __fabs((f32)(*slot - index));
                u32 step = fn_8025A1A4((f32)difference) & 7;
                if (step > 4) {
                    step = 8 - step;
                }
                if (step <= 1) {
                    u32 n = collected;
                    collected = n + 1;
                    candidates[n] = *slot;
                }
            }
        }
        *count = collected & 0xFF;
    }
}

u8 route_actor_pick_open_direction_adjacent(RouteActorPickOpenDirectionAdjacentEntity *entity, u8 index)
{
    u8 slots[8];
    u8 candidates[8];
    u8 picked;
    s32 count;
    u32 pick;
    s32 ok;
    u8 result = 8;
    RouteActorPickOpenDirectionAdjacentVector angles;

    if (entity != 0 && entity->inner_1C8 != 0 && index < 8) {
        slots[0] = 0;
        slots[1] = 1;
        slots[2] = 2;
        slots[3] = 3;
        slots[4] = 4;
        slots[5] = 5;
        slots[6] = 6;
        slots[7] = 7;
        fn_800F4E08_collect(slots, candidates, index, &count);
        picked = 8;
        if (candidates != 0) {
            pick = fn_8025A1A4((f32)((u8)count + 1) * (lbl_80349A50 * (f32)game_rand()));
            if (pick < (u8)count) {
                picked = candidates[pick];
            } else {
                picked = 8;
            }
        }
        result = picked;
        if (picked != 8) {
            ok = 0;
            if (entity != 0 && entity->inner_1C8 != 0) {
                actor_record_rotation_angles(entity, &angles);
                angles.y += picked << 13;
                if (fn_800F4E08_probe(entity, &angles, entity->field_164)) {
                    ok = 1;
                }
            }
            if (!ok) {
                result = 8;
            }
        }
    }
    return result;
}
