typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct DoorTurnStepItem {
    char pad_00[0x54];
    f32 offset_54;
} DoorTurnStepItem;

typedef struct DoorTurnStepObject {
    char pad_00[0x48];
    s32 y_48;
    char pad_4C[0xC8];
    s32 target_114;
    char pad_118[0x4C];
    f32 rate_164;
    char pad_168[0x60];
    DoorTurnStepItem *item_1C8;
    char pad_1CC[0x88];
    f32 goal_254;
} DoorTurnStepObject;


extern s32 route_has_controller(DoorTurnStepObject *object);

static inline s32 fn_800E0634_reached(f32 rate, s16 value, s32 target)
{
    s32 done = 0;

    if (0.0f == rate || (rate < 0.0f && value <= (s16)target) || (rate > 0.0f && value >= (s16)target)) {
        done = 1;
    }
    return done;
}


static inline void fn_800E0634_set(DoorTurnStepObject *object, s32 value)
{
    if (object != 0) {
        object->target_114 = value;
        object->y_48 = object->target_114;
        if (route_has_controller(object) != 0) {
            object->y_48 += (s32)(182.04445f * object->item_1C8->offset_54);
        }
    }
}


static inline s32 fn_800E0634_turn(DoorTurnStepObject *object, f32 rate, s32 target)
{
    s32 done = 0;
    s16 target16 = (s16)target;
    s32 next;

    if (object == 0) {
        done = 1;
    } else if (fn_800E0634_reached(rate, (s16)object->target_114, target16)) {
        done = 1;
    } else {
        next = object->target_114 + (s16)(s32)(182.04445f * rate);
        if (fn_800E0634_reached(rate, (s16)next, target16)) {
            next = target;
            done = 1;
        }
        fn_800E0634_set(object, next);
    }
    return done;
}

s32 door_turn_step(DoorTurnStepObject *object)
{
    f32 rate = object->rate_164;
    s32 target = (s32)(182.04445f * object->goal_254);

    return fn_800E0634_turn(object, rate, target);
}
