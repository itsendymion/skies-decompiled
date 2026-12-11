typedef signed int s32;
typedef float f32;

typedef struct RouteActorAnimatedPauseStepRouteAnimState RouteActorAnimatedPauseStepRouteAnimState;
typedef struct RouteActorAnimatedPauseStepRouteControllerRecord RouteActorAnimatedPauseStepRouteControllerRecord;
typedef struct RouteActorAnimatedPauseStepRouteController RouteActorAnimatedPauseStepRouteController;
typedef struct RouteActorAnimatedPauseStepRouteObject RouteActorAnimatedPauseStepRouteObject;

struct RouteActorAnimatedPauseStepRouteAnimState {
    char pad_00[0x8];
    s32 wrapped_08;
};

struct RouteActorAnimatedPauseStepRouteControllerRecord {
    char pad_00[0x50];
    s32 state_50;
};

struct RouteActorAnimatedPauseStepRouteController {
    char pad_00[0x10];
    RouteActorAnimatedPauseStepRouteControllerRecord* record_10;
};

struct RouteActorAnimatedPauseStepRouteObject {
    char pad_000[0xE8];
    void* resource_E8;
    char pad_0EC[0x94];
    s32 timer_180;
    char pad_184[0xC];
    f32 value_190;
    char pad_194[0x4];
    s32 wrapped_198;
    char pad_19C[0x14];
    RouteActorAnimatedPauseStepRouteAnimState* anim_1B0;
    char pad_1B4[0x14];
    RouteActorAnimatedPauseStepRouteController* controller_1C8;
};

extern s32 script_actor_step(RouteActorAnimatedPauseStepRouteObject* route);
extern s32 route_parameter_count_at_least(RouteActorAnimatedPauseStepRouteObject* route, s32 threshold);
extern s32 route_parameter_count_above(RouteActorAnimatedPauseStepRouteObject* route, s32 threshold);
extern s32 route_update_detailed_draw_and_advance(RouteActorAnimatedPauseStepRouteObject* route);
extern s32 route_update_detailed_draw_and_animate(RouteActorAnimatedPauseStepRouteObject* route);

s32 route_actor_animated_pause_step(RouteActorAnimatedPauseStepRouteObject* route)
{
    s32 state;
    s32 condition;
    s32 timer;
    s32 result;

    result = 1;
    if (route != 0 && route->anim_1B0 != 0) {
        result = 0;
        if (script_actor_step(route) == 0) {
            condition = 1;
            if (route != 0) {
                state = 0;
                if (route_parameter_count_at_least(route, 21) != 0) {
                    state = 0;
                    if (route_parameter_count_above(route, 19) != 0) {
                        state = route->controller_1C8->record_10->state_50;
                    }
                }
                condition = state == 0;
                if (condition == 0) {
                    condition = route->anim_1B0->wrapped_08 != 0;
                }
            }
            if (condition != 0) {
                route_update_detailed_draw_and_advance(route);
            } else {
                route_update_detailed_draw_and_animate(route);
            }

            if (route->wrapped_198 != 0) {
                route->value_190 = 0.0f;
            }

            timer = route->timer_180;
            if (timer > 0) {
                timer--;
            }
            route->timer_180 = timer;
            if (timer > 0) {
                if (route->wrapped_198 == 0 && route->resource_E8 != 0) {
                    goto finish;
                }

                condition = 1;
                if (route != 0) {
                    state = 0;
                    if (route_parameter_count_at_least(route, 21) != 0) {
                        state = 0;
                        if (route_parameter_count_above(route, 19) != 0) {
                            state = route->controller_1C8->record_10->state_50;
                        }
                    }
                    condition = state == 0;
                    if (condition == 0) {
                        condition = route->anim_1B0->wrapped_08 != 0;
                    }
                }
                if (condition == 0) {
                    goto finish;
                }
            }
            result = 1;
        }
    }

finish:
    return result;
}
