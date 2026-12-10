typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn8015D910Vec {
    float x;
    float y;
    float z;
} Fn8015D910Vec;

typedef struct Fn8015D910GroundQuery {
    Fn8015D910Vec vec;
    float value;
    s16 valid;
} Fn8015D910GroundQuery;

typedef struct Fn8015D910Inner {
    u8 pad0[0x38];
    float x;
    float y;
    float z;
    int rotX;
    int rotY;
    int rotZ;
    u8 pad50[0x168];
    void *unk1B8;
} Fn8015D910Inner;

typedef struct Fn8015D910Outer {
    u8 pad0[0x8];
    Fn8015D910Inner *inner;
} Fn8015D910Outer;

typedef struct Fn8015D910Self {
    u8 pad0[0x38];
    float x;
    float y;
    float z;
    u8 pad44[0xC0];
    float prevX;
    float prevY;
    float prevZ;
    u8 pad110[0xC8];
    Fn8015D910Outer *outer;
} Fn8015D910Self;

typedef struct Fn8015D910Arg {
    u8 pad0[0x1C];
    float x;
    float y;
    float z;
    float rotX;
    float rotY;
    float rotZ;
    u32 unk34;
} Fn8015D910Arg;

extern float lbl_8034AA30;
extern float lbl_8034AA4C;
extern float lbl_8034AA50;

extern int ground_floor_position(float *vec, void *arg);
extern int ground_heights_below(int arg0, Fn8015D910GroundQuery *query, int arg2);
extern void actor_snap_to_named_floor(Fn8015D910Inner *inner, u32 arg);
extern void actor_sync_collision_list(Fn8015D910Inner *inner);

/*
 * Script command 4 (actor_message_table): places the target (FLT_MAX keeps x/z,
 * FLT_MIN snaps y to the ground) and sets its rotation from degrees.
 */
int script_cmd_place_rotation(Fn8015D910Self *self, Fn8015D910Arg *arg) {
    Fn8015D910Outer *outer = self->outer;
    Fn8015D910Inner *inner = outer->inner;
    float oldY;
    float value;
    Fn8015D910GroundQuery groundQuery;

    if (arg->unk34 != 0x7FFFFFFF) {
        actor_snap_to_named_floor(inner, arg->unk34);
    }

    if (lbl_8034AA4C != arg->x) {
        inner->x = arg->x;
    }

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

    if (lbl_8034AA4C != arg->z) {
        inner->z = arg->z;
    }
    /* Degrees to 65536-per-turn units (lbl_8034AA30 = 182.044). */
    if (lbl_8034AA4C != arg->rotX) {
        inner->rotX = lbl_8034AA30 * arg->rotX;
    }
    if (lbl_8034AA4C != arg->rotY) {
        inner->rotY = lbl_8034AA30 * arg->rotY;
    }
    if (lbl_8034AA4C != arg->rotZ) {
        inner->rotZ = lbl_8034AA30 * arg->rotZ;
    }
    actor_sync_collision_list(inner);

    self->prevX = self->x;
    self->prevY = self->y;
    self->prevZ = self->z;
    return 0;
}
