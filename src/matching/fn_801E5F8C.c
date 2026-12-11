typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct RouteFloatState801E5F8C RouteFloatState801E5F8C;
typedef struct RouteObject801E5F8C RouteObject801E5F8C;

typedef struct ActorStepMotionAndTextureRouteAnimState {
    u16 value_00;
    s16 count_02;
    int* table_04;
    int wrapped_08;
    s16 index_0C;
    s16 timer_0E;
    s16 period_10;
    s16 step_12;
} ActorStepMotionAndTextureRouteAnimState;

#define FLOAT_STATE(obj) (*(RouteFloatState801E5F8C**)((u8*)(obj) + 0xE8))
#define FLOAT_COUNT(state) (*(u32*)((u8*)(state) + 4))
#define FRAME(obj) (*(f32*)((u8*)(obj) + 0x18C))
#define STEP(obj) (*(f32*)((u8*)(obj) + 0x190))
#define WRAPPED(obj) (*(int*)((u8*)(obj) + 0x198))
#define ANIM(obj) (*(ActorStepMotionAndTextureRouteAnimState**)((u8*)(obj) + 0x1B0))

extern f32 lbl_8034BFF0;
extern f32 lbl_8034C004;

extern void route_object_draw_scroll_slot_motion(void* route);
extern void route_object_draw_scroll_slot(void* route);

void actor_step_motion_and_texture(void* route, int update_anim, int update_float) {
    RouteObject801E5F8C* obj = (RouteObject801E5F8C*)route;
    int animate = update_anim;

    if (update_float != 0) {
        route_object_draw_scroll_slot_motion(obj);
        if (FLOAT_STATE(obj) != 0) {
            f32 zero = lbl_8034BFF0;

            FRAME(obj) += STEP(obj);
            if (zero > STEP(obj)) {
                if (zero > FRAME(obj)) {
                    WRAPPED(obj) = 1;
                    FRAME(obj) = (f32)FLOAT_COUNT(FLOAT_STATE(obj)) - lbl_8034C004;
                }
            } else if (FRAME(obj) > (f32)FLOAT_COUNT(FLOAT_STATE(obj)) - lbl_8034C004) {
                WRAPPED(obj) = 1;
                FRAME(obj) = zero;
            }
        }
    } else {
        route_object_draw_scroll_slot(obj);
        WRAPPED(obj) = 1;
    }

    if (animate != 0) {
        if (ANIM(obj) != 0 && ANIM(obj)->table_04 != 0) {
            ANIM(obj)->timer_0E -= 1;
            if (ANIM(obj)->timer_0E <= 0) {
                ANIM(obj)->index_0C += ANIM(obj)->step_12;
                if (ANIM(obj)->index_0C < 0 || ANIM(obj)->count_02 <= ANIM(obj)->index_0C) {
                    if (ANIM(obj)->step_12 >= 0) {
                        ANIM(obj)->index_0C = 0;
                    } else {
                        ANIM(obj)->index_0C = ANIM(obj)->count_02 - 1;
                    }
                    ANIM(obj)->wrapped_08 = 1;
                }
                ANIM(obj)->value_00 = ANIM(obj)->table_04[ANIM(obj)->index_0C];
                ANIM(obj)->timer_0E = ANIM(obj)->period_10;
            }
        }
    }
}
