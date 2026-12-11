typedef signed short s16;

typedef struct RouteObjectRestartFrameAnimationRouteAnimState {
    s16 value_00;
    s16 count_02;
    int* table_04;
    int wrapped_08;
    s16 index_0C;
    s16 timer_0E;
    s16 period_10;
} RouteObjectRestartFrameAnimationRouteAnimState;

typedef struct RouteObjectRestartFrameAnimationRouteObject {
    char pad_000[0x1B0];
    RouteObjectRestartFrameAnimationRouteAnimState* anim_1B0;
} RouteObjectRestartFrameAnimationRouteObject;

/*
 * Restarts a route object's frame-table animation at index (0 when out
 * of range) and reloads its value and timer.
 */
void route_object_restart_frame_animation(RouteObjectRestartFrameAnimationRouteObject* route, s16 index) {
    RouteObjectRestartFrameAnimationRouteAnimState* anim = route->anim_1B0;

    if (anim == 0) {
        return;
    }

    if (anim->table_04 != 0) {
        if (index >= 0 && index < anim->count_02) {
            anim->index_0C = index;
        } else {
            anim->index_0C = 0;
            index = 0;
        }

        anim->wrapped_08 = 0;
        anim->value_00 = anim->table_04[index];
        anim->timer_0E = anim->period_10;
    } else {
        anim->value_00 = 0;
    }
}
