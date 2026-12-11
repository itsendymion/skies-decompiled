typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ActorPickDirectionAdjacentVector {
    s32 x;
    s32 y;
    s32 z;
} ActorPickDirectionAdjacentVector;

typedef struct ActorPickDirectionAdjacentEntity {
    u8 pad_000[0x1C8];
    void *inner_1C8;
} ActorPickDirectionAdjacentEntity;

extern const f32 lbl_8034C05C;
extern const f32 lbl_8034C114;

extern s32 game_rand(void);
extern u32 fn_8025A1A4(f32 value);
extern void actor_record_rotation_angles(ActorPickDirectionAdjacentEntity *entity, ActorPickDirectionAdjacentVector *output);

/* The u16 index width is register-evidenced only (a judgment call,
 * as the field_puzzle_lead_plan_wander helpers). */
static inline void fn_801EDF24_collect(u8 *slots, u8 *candidates, unsigned short index, s32 *count)
{
    u8 *slot = slots;
    s32 i;
    u32 collected;

    *count = 8;
    if (lbl_8034C05C * (f32)game_rand() < lbl_8034C114) {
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

static inline s32 fn_801EDF24_face(ActorPickDirectionAdjacentEntity *entity, u8 octant)
{
    s32 ok = 0;
    ActorPickDirectionAdjacentVector angles;

    if (entity != 0 && entity->inner_1C8 != 0) {
        actor_record_rotation_angles(entity, &angles);
        angles.y += octant << 13;
        ok = 1;
    }
    return ok;
}

u8 actor_pick_direction_adjacent(ActorPickDirectionAdjacentEntity *entity, u8 index)
{
    u8 slots[8];
    u8 candidates[8];
    u8 picked;
    s32 count;
    u32 pick;
    u8 result = 8;

    if (entity != 0 && entity->inner_1C8 != 0 && index < 8) {
        slots[0] = 0;
        slots[1] = 1;
        slots[2] = 2;
        slots[3] = 3;
        slots[4] = 4;
        slots[5] = 5;
        slots[6] = 6;
        slots[7] = 7;
        fn_801EDF24_collect(slots, candidates, index, &count);
        picked = 8;
        if (candidates != 0) {
            pick = fn_8025A1A4((f32)((u8)count + 1) * (lbl_8034C05C * (f32)game_rand()));
            if (pick < (u8)count) {
                picked = candidates[pick];
            } else {
                picked = 8;
            }
        }
        result = picked;
        if (picked != 8 && !fn_801EDF24_face(entity, picked)) {
            result = 8;
        }
    }
    return result;
}
