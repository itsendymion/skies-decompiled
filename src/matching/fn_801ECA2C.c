typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct FieldPuzzleLeadPlanWanderRotation {
    s32 x;
    s32 y;
    s32 z;
} FieldPuzzleLeadPlanWanderRotation;

typedef struct FieldPuzzleLeadPlanWanderProfile {
    u8 pad_00[0x2C];
    u32 range_2C;
} FieldPuzzleLeadPlanWanderProfile;

typedef struct FieldPuzzleLeadPlanWanderInner {
    u8 pad_00[0x10];
    FieldPuzzleLeadPlanWanderProfile *profile_10;
    u8 pad_14[0x30];
    Vec3f position_44;
} FieldPuzzleLeadPlanWanderInner;

typedef struct FieldPuzzleLeadPlanWanderObject {
    u8 pad_000[0x38];
    Vec3f position_38;
    u8 pad_044[0x18];
    Vec3f velocity_5C;
    u8 pad_068[0x9C];
    Vec3f target_104;
    u8 pad_110[0x58];
    s16 state_168;
    u8 pad_16A[0x6];
    u16 route_170;
    u8 pad_172[0x56];
    FieldPuzzleLeadPlanWanderInner *inner_1C8;
    u8 pad_1CC[0x30];
    s16 timer_1FC;
    s16 timer_1FE;
    u8 pad_200[0xC];
    s32 yaw_20C;
    u8 pad_210[0xC];
    u8 route_21C;
    u8 mode_21D;
} FieldPuzzleLeadPlanWanderObject;

extern const f32 lbl_8034C020;
extern const f32 lbl_8034C028;
extern const f32 lbl_8034C05C;
extern const f32 lbl_8034C10C;

extern f32 points_distance(const Vec3f *left, const Vec3f *right);
extern s32 game_rand(void);
extern void actor_record_motion_restart(FieldPuzzleLeadPlanWanderObject *object, u32 index);
extern s32 route_parameter_count_at_least(FieldPuzzleLeadPlanWanderObject *object, s32 id);
extern void record_rotation_between_points(Vec3f *from, Vec3f *to, FieldPuzzleLeadPlanWanderRotation *output);
extern void actor_record_rotation_angles(FieldPuzzleLeadPlanWanderObject *object, FieldPuzzleLeadPlanWanderRotation *output);
extern s32 actor_pick_direction_near(FieldPuzzleLeadPlanWanderObject *object, s32 octant, s32 flag);
extern s32 actor_pick_direction_adjacent(FieldPuzzleLeadPlanWanderObject *object, u8 octant);

static inline void fn_801ECA2C_set_route(FieldPuzzleLeadPlanWanderObject *object, u16 index) {
    if (object == 0) {
        return;
    }
    object->route_170 = index;
    actor_record_motion_restart(object, object->route_170);
}

static inline void fn_801ECA2C_change_route(FieldPuzzleLeadPlanWanderObject *object, u16 index) {
    if (object == 0) {
        return;
    }
    if (index != object->route_170) {
        fn_801ECA2C_set_route(object, index);
    }
}

static inline void fn_801ECA2C_restart(FieldPuzzleLeadPlanWanderObject *object, u16 index) {
    if (object == 0) {
        return;
    }
    object->velocity_5C.x = lbl_8034C020;
    object->velocity_5C.y = lbl_8034C020;
    object->velocity_5C.z = lbl_8034C020;
    object->target_104.x = object->position_38.x;
    object->target_104.y = object->position_38.y;
    object->target_104.z = object->position_38.z;
    fn_801ECA2C_change_route(object, index);
}

static inline void fn_801ECA2C_look(FieldPuzzleLeadPlanWanderObject *object, FieldPuzzleLeadPlanWanderInner *inner,
                                    FieldPuzzleLeadPlanWanderRotation *output) {
    if (object != 0 && inner != 0 && output != 0) {
        record_rotation_between_points(&object->position_38, &inner->position_44, output);
    }
}

static inline u8 fn_801ECA2C_octant(FieldPuzzleLeadPlanWanderObject *object, s32 target) {
    FieldPuzzleLeadPlanWanderRotation rotation;
    s8 sector;
    s32 octant;
    u8 result;

    result = 0;
    if (object != 0) {
        actor_record_rotation_angles(object, &rotation);
        sector = ((target - rotation.y + 0x1000) / 0x2000) % 8;
        octant = sector;
        if (octant < 0) {
            octant += 8;
        }
        result = octant;
    }
    return result;
}

static inline u8 fn_801ECA2C_octant_toward(FieldPuzzleLeadPlanWanderObject *object, FieldPuzzleLeadPlanWanderInner *inner) {
    FieldPuzzleLeadPlanWanderRotation look;
    u8 result;

    result = 0;
    if (object != 0) {
        fn_801ECA2C_look(object, inner, &look);
        result = fn_801ECA2C_octant(object, look.y);
    }
    return result;
}

static inline s32 fn_801ECA2C_yaw(FieldPuzzleLeadPlanWanderObject *object, u8 octant) {
    FieldPuzzleLeadPlanWanderRotation rotation;
    s32 result;

    result = 0;
    if (object != 0) {
        actor_record_rotation_angles(object, &rotation);
        result = rotation.y + (octant << 13);
        result %= 0x10000;
    }
    return result;
}

static inline u16 fn_801ECA2C_turn(FieldPuzzleLeadPlanWanderObject *object, s32 result, u8 mode) {
    struct TurnState {
        u16 state;
        u8 octant;
    } turn;

    turn.state = 0x16;
    if (object != 0) {
        turn.octant = result;
        if (turn.octant == 8) {
            turn.state = mode + 2;
        } else if (object->yaw_20C != fn_801ECA2C_yaw(object, turn.octant)) {
            object->yaw_20C = fn_801ECA2C_yaw(object, turn.octant);
            object->mode_21D = mode;
            turn.state = 7;
        } else {
            turn.state = mode;
        }
    }
    return turn.state;
}

static inline u8 fn_801ECA2C_pick(FieldPuzzleLeadPlanWanderObject *object) {
    u8 index;

    index = 0;
    if (lbl_8034C05C * (f32)game_rand() < lbl_8034C028) {
        index = object->route_21C;
    }
    return index;
}

static inline s32 fn_801ECA2C_should_chase(FieldPuzzleLeadPlanWanderObject *object) {
    struct RouteLimitQuery {
        s32 ready;
        s32 chase;
    } query;

    query.chase = 1;
    if (object != 0) {
        query.chase = 0;
        query.ready = 0;
        if (route_parameter_count_at_least(object, 0xF) != 0) {
            if ((f32)object->inner_1C8->profile_10->range_2C != 0.0f) {
                query.ready = 1;
            }
        }
        if (query.ready != 0) {
            if (points_distance(&object->position_38, &object->inner_1C8->position_44) >=
                (f32)object->inner_1C8->profile_10->range_2C) {
                query.chase = 1;
            }
        }
    }
    return query.chase;
}

static inline s32 fn_801ECA2C_chase_target(FieldPuzzleLeadPlanWanderObject *object) {
    s32 result;

    result = 8;
    if (object != 0 && object->inner_1C8 != 0) {
        result = actor_pick_direction_near(object, fn_801ECA2C_octant_toward(object, object->inner_1C8), 1);
    }
    return result;
}

static inline s32 fn_801ECA2C_wander_target(FieldPuzzleLeadPlanWanderObject *object) {
    /* No prototype is in scope for this call: the octant is promoted to int
       (zero-extended after the object argument), unlike the call in the caller. */
    extern s32 actor_pick_direction_adjacent();
    s32 result;

    result = 8;
    if (object != 0 && object->inner_1C8 != 0) {
        result = actor_pick_direction_adjacent(object, fn_801ECA2C_octant_toward(object, object->inner_1C8));
    }
    return result;
}

u16 field_puzzle_lead_plan_wander(FieldPuzzleLeadPlanWanderObject *object, s32 force) {
    f32 distance;
    u8 index;
    s32 chase;
    u16 state;

    state = 0x16;
    if (object != 0) {
        distance = points_distance(&object->position_38, &object->target_104);
        if (object->timer_1FC <= 0) {
            index = fn_801ECA2C_pick(object);
            if (index != 0) {
                fn_801ECA2C_restart(object, index);
                return 6;
            }
        }
        if (distance >= (f32)object->inner_1C8->profile_10->range_2C) {
            chase = fn_801ECA2C_should_chase(object);
            if (chase != 0) {
                state = fn_801ECA2C_turn(object, fn_801ECA2C_chase_target(object), 9);
                return state;
            }
        }
        if (object->timer_1FE <= 0) {
            if (lbl_8034C05C * (f32)game_rand() < lbl_8034C028) {
                object->timer_1FE = 300;
                state = fn_801ECA2C_turn(object, fn_801ECA2C_wander_target(object), 0xE);
                return state;
            }
        }
        if (force != 0 || distance >= lbl_8034C10C) {
            state = fn_801ECA2C_turn(object, actor_pick_direction_adjacent(object, fn_801ECA2C_octant(object, object->yaw_20C)), 2);
        } else {
            state = object->state_168;
        }
    }
    return state;
}
