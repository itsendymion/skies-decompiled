typedef signed short s16;
typedef unsigned short u16;

typedef struct RouteObjectSetAnimationDirectionRouteAnimState {
    u16 value_00;
    s16 count_02;
    int* table_04;
    int wrapped_08;
    s16 index_0C;
    s16 timer_0E;
    s16 period_10;
    s16 step_12;
} RouteObjectSetAnimationDirectionRouteAnimState;

typedef struct RouteObjectSetAnimationDirectionRouteObject {
    char pad_000[0x1B0];
    RouteObjectSetAnimationDirectionRouteAnimState* anim_1B0;
} RouteObjectSetAnimationDirectionRouteObject;

/*
 * Sets a route animation's step direction and restarts it at the first
 * (step >= 0) or last frame-table entry.
 */
void route_object_set_animation_direction(RouteObjectSetAnimationDirectionRouteObject* route, s16 step) {
    RouteObjectSetAnimationDirectionRouteAnimState* anim = route->anim_1B0;

    if (anim == 0) {
        return;
    }

    if (anim->table_04 != 0) {
        anim->step_12 = step;

        if (step >= 0) {
            anim->index_0C = 0;
        } else {
            anim->index_0C = anim->count_02 - 1;
        }

        anim->wrapped_08 = 0;
        anim->value_00 = anim->table_04[anim->index_0C];
        anim->timer_0E = anim->period_10;
    } else {
        anim->value_00 = 0;
    }
}
