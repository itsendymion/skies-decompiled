typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

typedef struct CountRecord {
    u8 pad_00[0x2C];
    u32 count_2C;
} CountRecord;

typedef struct FieldPuzzleLeadPlanApproachController {
    u8 pad_00[0x10];
    CountRecord *record_10;
    u8 pad_14[0x30];
    Vec3f position_44;
} FieldPuzzleLeadPlanApproachController;

typedef struct FieldPuzzleLeadPlanApproachObject {
    u8 pad_0000[0x38];
    Vec3f position_38;
    u8 pad_0044[0x18];
    Vec3f position_5C;
    u8 pad_0068[0x9C];
    Vec3f position_104;
    u8 pad_0110[0x54];
    f32 field_164;
    s16 field_168;
    u8 pad_016A[6];
    u16 field_170;
    u8 pad_0172[0x56];
    FieldPuzzleLeadPlanApproachController *controller_1C8;
    u8 pad_01CC[0x30];
    s16 field_1FC;
    u8 pad_01FE[0xE];
    s32 field_20C;
    u8 pad_0210[0xC];
    u8 field_21C;
    u8 state_21D;
} FieldPuzzleLeadPlanApproachObject;

extern const f32 lbl_8034C020;
extern const f32 lbl_8034C028;
extern const f64 lbl_8034C040;
extern const f64 lbl_8034C048;
extern const f32 lbl_8034C05C;
extern const f32 lbl_8034C10C;
extern const f32 lbl_8034C110;
extern f32 puzzle_lead_approach_step[3];

extern f32 points_distance(const Vec3f *left, const Vec3f *right);
extern s32 points_within_xz_distance(Vec3f *left, Vec3f *right, f32 distance);
extern void record_rotation_between_points(Vec3f *left, Vec3f *right, void *output);
extern void actor_record_rotation_angles(void *object, Vec3i *output);
extern void actor_record_motion_restart(FieldPuzzleLeadPlanApproachObject *object, u32 value);
extern s32 route_parameter_count_at_least(FieldPuzzleLeadPlanApproachObject *object, u32 threshold);
extern s32 game_rand(void);
extern s32 actor_pick_direction_near(FieldPuzzleLeadPlanApproachObject *object, s32 value, u8 enabled);

static inline void set_action(FieldPuzzleLeadPlanApproachObject *object, u16 action)
{
    if (object) {
        object->field_170 = action;
        actor_record_motion_restart(object, object->field_170);
    }
}

static inline void change_action(FieldPuzzleLeadPlanApproachObject *object, u16 action)
{
    if (object && action != object->field_170) {
        set_action(object, action);
    }
}

static inline void stop_for_action(FieldPuzzleLeadPlanApproachObject *object, u8 action)
{
    if (object) {
        object->position_5C.x = lbl_8034C020;
        object->position_5C.y = lbl_8034C020;
        object->position_5C.z = lbl_8034C020;
        object->position_104.x = object->position_38.x;
        object->position_104.y = object->position_38.y;
        object->position_104.z = object->position_38.z;
        change_action(object, action);
    }
}

static inline s32 beyond_route_limit(FieldPuzzleLeadPlanApproachObject *object)
{
    struct RouteLimitQuery {
        s32 ready;
        s32 chase;
    } query;

    query.chase = 1;
    if (object != 0) {
        query.chase = 0;
        query.ready = 0;
        if (route_parameter_count_at_least(object, 15) != 0) {
            if (lbl_8034C020 != (f32)object->controller_1C8->record_10->count_2C) {
                query.ready = 1;
            }
        }
        if (query.ready != 0) {
            if (points_distance(&object->position_38, &object->controller_1C8->position_44) >=
                (f32)object->controller_1C8->record_10->count_2C) {
                query.chase = 1;
            }
        }
    }
    return query.chase;
}

static inline u8 pick_action(FieldPuzzleLeadPlanApproachObject *object)
{
    u8 action;

    action = 0;
    if (lbl_8034C05C * (f32)game_rand() < lbl_8034C028) {
        action = object->field_21C;
    }
    return action;
}

static inline void look_toward(FieldPuzzleLeadPlanApproachObject *object, FieldPuzzleLeadPlanApproachController *controller,
                               Vec3i *output)
{
    if (object != 0 && controller != 0 && output != 0) {
        record_rotation_between_points(&object->position_38, &controller->position_44, output);
    }
}

static inline u8 relative_sector(FieldPuzzleLeadPlanApproachObject *object, s32 heading)
{
    Vec3i current;
    s8 sector;
    s32 octant;
    u8 result;

    result = 0;
    if (object != 0) {
        actor_record_rotation_angles(object, &current);
        sector = ((heading - current.y + 0x1000) / 0x2000) % 8;
        octant = sector;
        if (octant < 0) {
            octant += 8;
        }
        result = octant;
    }
    return result;
}

static inline void face_controller(FieldPuzzleLeadPlanApproachObject *object, Vec3i *output)
{
    if (object != 0 && object->controller_1C8 != 0 && output != 0) {
        record_rotation_between_points(&object->position_38, &object->controller_1C8->position_44, output);
    }
}

static inline u8 target_sector(FieldPuzzleLeadPlanApproachObject *object, FieldPuzzleLeadPlanApproachController *controller)
{
    Vec3i look;
    u8 result;

    result = 0;
    if (object != 0) {
        look_toward(object, controller, &look);
        result = relative_sector(object, look.y);
    }
    return result;
}

static inline s32 sector_heading(FieldPuzzleLeadPlanApproachObject *object, u8 sector)
{
    Vec3i current;
    s32 result;

    result = 0;
    if (object != 0) {
        actor_record_rotation_angles(object, &current);
        result = current.y + (sector << 13);
        result %= 0x10000;
    }
    return result;
}

static inline u16 turn(FieldPuzzleLeadPlanApproachObject *object, s32 result, u8 mode)
{
    struct TurnState {
        u16 state;
        u8 sector;
    } turn;

    turn.state = 0x16;
    if (object != 0) {
        turn.sector = result;
        if (turn.sector == 8) {
            turn.state = mode + 2;
        } else if (object->field_20C != sector_heading(object, turn.sector)) {
            object->field_20C = sector_heading(object, turn.sector);
            object->state_21D = mode;
            turn.state = 7;
        } else {
            turn.state = mode;
        }
    }
    return turn.state;
}

static inline s32 chase_target(FieldPuzzleLeadPlanApproachObject *object)
{
    s32 result;

    result = 8;
    if (object != 0 && object->controller_1C8 != 0) {
        result = actor_pick_direction_near(object, target_sector(object, object->controller_1C8), 1);
    }
    return result;
}

u16 field_puzzle_lead_plan_approach(FieldPuzzleLeadPlanApproachObject *object, s32 force)
{
    Vec3i direction;
    f32 distance;
    u8 action;
    u16 result = 0x16;
    if (!object) {
        goto done;
    }
    distance = points_distance(&object->position_38, &object->position_104);
    if (points_within_xz_distance(&object->position_38, &object->controller_1C8->position_44,
                   object->field_164 * lbl_8034C028)) {
        object->position_38.x = object->controller_1C8->position_44.x;
        object->position_38.y = object->controller_1C8->position_44.y;
        object->position_38.z = object->controller_1C8->position_44.z;
        actor_record_rotation_angles(object, &direction);
        object->field_20C = direction.y;
        object->state_21D = 0x13;
        result = 7;
        goto done;
    }
    if (object->field_1FC <= 0) {
        action = pick_action(object);
        if (action) {
            stop_for_action(object, action);
            result = 0x12;
            goto done;
        }
    }
    if (distance >= lbl_8034C110 && beyond_route_limit(object)) {
        result = turn(object, chase_target(object), 9);
        goto done;
    }
    if (force || distance >= lbl_8034C10C) {
        puzzle_lead_approach_step[2] = object->field_164;
        face_controller(object, &direction);
        object->field_20C = direction.y;
        object->state_21D = 14;
        result = 7;
        goto done;
    }
    result = object->field_168;
done:
    return result;
}
