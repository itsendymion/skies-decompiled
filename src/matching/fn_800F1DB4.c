typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct RouteActorBeginHeightMoveObject {
    char pad_00[0x44];
    s32 x_44;
    s32 y_48;
    s32 z_4C;
    char pad_50[0x0C];
    f32 scale_5C;
    f32 scale_60;
    f32 scale_64;
    s32 step_68;
    s32 step_6C;
    s32 step_70;
    char pad_74[0x9C];
    s32 target_x_110;
    s32 target_y_114;
    s32 target_z_118;
    char pad_11C[0x74];
    f32 speed_190;
} RouteActorBeginHeightMoveObject;

extern const f32 lbl_80349A28;
extern const f32 lbl_80349A38;

void route_actor_begin_height_move(RouteActorBeginHeightMoveObject *object, s16 target, s32 speed, f32 *previous)
{
    s32 step;
    s16 delta;

    if (object == 0) {
        return;
    }
    object->step_70 = object->step_6C = object->step_68 = step = 0;
    object->scale_5C = lbl_80349A28;
    object->scale_60 = lbl_80349A28;
    object->scale_64 = lbl_80349A28;
    object->y_48 = (s16)object->y_48;
    object->target_x_110 = object->x_44;
    object->target_y_114 = object->y_48;
    object->target_z_118 = object->z_4C;
    object->target_y_114 = target;
    if (object != 0) {
        delta = object->target_y_114 - object->y_48;
        if (delta < 0) {
            step = -speed;
        } else if (delta > 0) {
            step = speed;
        }
    }
    object->step_6C = step;
    if (previous != 0) {
        *previous = object->speed_190;
    }
    object->speed_190 *= lbl_80349A38;
}
