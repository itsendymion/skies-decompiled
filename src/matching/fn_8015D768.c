typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn8015D768Vec {
    float x;
    float y;
    float z;
} Fn8015D768Vec;

typedef struct Fn8015D768GroundQuery {
    Fn8015D768Vec vec;
    float value;
    s16 valid;
} Fn8015D768GroundQuery;

typedef struct Fn8015D768Inner {
    u8 pad0[0x38];
    float x;
    float y;
    float z;
    Fn8015D768Vec delta;
    u8 pad50[0x168];
    void *unk1B8;
} Fn8015D768Inner;

typedef struct Fn8015D768Outer {
    u8 pad0[0x8];
    Fn8015D768Inner *inner;
} Fn8015D768Outer;

typedef struct Fn8015D768Self {
    u8 pad0[0x38];
    float x;
    float y;
    float z;
    u8 pad44[0xC0];
    float prevX;
    float prevY;
    float prevZ;
    u8 pad110[0xC8];
    Fn8015D768Outer *outer;
} Fn8015D768Self;

typedef struct Fn8015D768Arg {
    u8 pad0[0x1C];
    float x;
    float y;
    float z;
    float targetX;
    float targetY;
    float targetZ;
    u32 unk34;
} Fn8015D768Arg;

extern float lbl_8034AA48;
extern float lbl_8034AA4C;
extern float lbl_8034AA50;

extern int ground_floor_position(float *vec, void *arg);
extern int ground_heights_below(int arg0, Fn8015D768GroundQuery *query, int arg2);
extern void actor_snap_to_named_floor(Fn8015D768Inner *inner, u32 arg);
extern void direction_to_rotation(Fn8015D768Vec *src, Fn8015D768Vec *dst);
extern void actor_sync_collision_list(Fn8015D768Inner *inner);

/*
 * Script command 5 (actor_message_table): places the target (FLT_MAX keeps x/z,
 * FLT_MIN snaps y to the ground), then faces it toward the message point.
 */
int script_cmd_place_facing(Fn8015D768Self *self, Fn8015D768Arg *arg) {
    Fn8015D768Outer *outer = self->outer;
    Fn8015D768Inner *inner = outer->inner;
    float oldY;
    float value;
    Fn8015D768GroundQuery groundQuery;
    Fn8015D768Vec delta;

    if (lbl_8034AA4C != arg->x) {
        inner->x = arg->x;
    }
    if (lbl_8034AA4C != arg->y) {
        inner->y = arg->y;
    }
    if (lbl_8034AA4C != arg->z) {
        inner->z = arg->z;
    }

    /* A FLT_MIN y has already been stored above, so oldY is the sentinel. */
    oldY = inner->y;
    if (lbl_8034AA50 == arg->y) {
        if (inner->unk1B8 != 0) {
            if (ground_floor_position(&inner->x, inner->unk1B8) == 0) {
                inner->y = oldY;
            }
        } else {
            groundQuery.vec.x = inner->x;
            groundQuery.vec.y = oldY;
            groundQuery.vec.z = inner->z;
            if (ground_heights_below(0xFFFF, &groundQuery, 1) != 0) {
                if (groundQuery.valid != 0) {
                    value = groundQuery.value;
                } else {
                    value = oldY;
                }
                inner->y = value;
            }
        }
    } else {
        inner->y = arg->y;
    }

    if (arg->unk34 != 0x7FFFFFFF) {
        actor_snap_to_named_floor(inner, arg->unk34);
    }

    /* A FLT_MIN target y keeps the direction level (0.0). */
    delta.x = arg->targetX - inner->x;
    if (lbl_8034AA50 == arg->targetY) {
        value = lbl_8034AA48;
    } else {
        value = arg->targetY - inner->y;
    }
    delta.y = value;
    delta.z = arg->targetZ - inner->z;
    direction_to_rotation(&delta, &inner->delta);
    actor_sync_collision_list(inner);

    self->prevX = self->x;
    self->prevY = self->y;
    self->prevZ = self->z;
    return 0;
}
