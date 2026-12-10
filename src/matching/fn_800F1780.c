typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[6];
    f32 field_20;
    void *route_24;
} RouteTask;

typedef struct RouteObject {
    u8 pad_000[0x05C];
    f32 velocity_x, velocity_y, velocity_z;
    u8 pad_068[0x04C];
    Vec3 position;
    u8 pad_0C0[0x040];
    void *saved_stack_100;
    u8 pad_104[0x054];
    f32 direction_x, direction_y, direction_z, field_164;
    u8 pad_168[0x020];
    u32 flags_188;
    u8 pad_18C[0x078];
    s16 field_204, field_206, field_208;
    u8 pad_20A[0x042];
    f32 field_24C, field_250, field_254, field_258;
    void *field_25C;
    u8 pad_260[8];
    void **field_268;
} RouteObject;

typedef struct RouteData {
    u8 pad_00[4];
    s32 field_04;
} RouteData;

extern const f32 lbl_80349A00, lbl_80349A04, lbl_80349A0C;
extern const f32 lbl_80349A14, lbl_80349A18, lbl_80349A1C;
extern const f32 lbl_80349A20, lbl_80349A24;
extern double __fabs(double);
extern s32 game_rand(void);
extern void route_path_sample(Vec3 *, Vec3 *, Vec3 *, RouteData *, f32);
extern void route_object_draw_plain_wrapped(RouteObject *);
extern void route_task_release(RouteTask *);

void route_path_particle(RouteTask *task) {
    RouteObject *route = task->route_24;
    RouteTask *parent = *(RouteTask **)((u8 *)task + 8);
    RouteObject *owner;
    RouteData *path;
    if ((*(u8 *)((u8 *)parent + 0x18) & 0x40) == 0) {
        owner = parent->route_24;
        path = owner->field_25C;
    } else
        task->state_19 = 0xFF;
    switch (task->state_19) {
    case 0: {
        f32 step;
        f32 frame;
        if (lbl_80349A04 != route->field_254)
            route->velocity_x += route->field_254 * (lbl_80349A00 * game_rand());
        step = route->velocity_x;
        if (lbl_80349A18 > (f32)__fabs(step))
            step = lbl_80349A14;
        route->field_250 = step;
        frame = lbl_80349A04;
        if (lbl_80349A04 > route->field_250)
            frame = (f32)path->field_04 - lbl_80349A0C;
        route->field_24C = frame;
        if (lbl_80349A04 != route->field_164 || lbl_80349A04 != route->field_258) {
            route->field_164 += route->field_258 * (lbl_80349A00 * game_rand());
            if (lbl_80349A1C > lbl_80349A20 * (lbl_80349A00 * game_rand()))
                route->field_164 = -route->field_164;
            route->velocity_x = route->direction_x * route->field_164;
            route->velocity_y = route->direction_y * route->field_164;
            route->velocity_z = route->direction_z * route->field_164;
        } else
            route->velocity_x = route->velocity_y = route->velocity_z = lbl_80349A04;
        task->field_20 = lbl_80349A24;
        task->state_19 = 1;
        break;
    }
    case 1:
        if (owner->flags_188 & 2) {
            u32 local[2];
            u32 *old;
            route_path_sample(&route->position, (Vec3 *)((u8 *)route + 0x50),
                        (Vec3 *)((u8 *)route + 0x1C), path, route->field_24C);
            route->position.x += route->velocity_x;
            route->position.y += route->velocity_y;
            route->position.z += route->velocity_z;
            old = route->saved_stack_100;
            route->saved_stack_100 = local;
            local[1] = old[1];
            local[0] = (u32)((u8 *)*route->field_268 + route->field_208 * 12);
            route_object_draw_plain_wrapped(route);
            route->saved_stack_100 = old;
        }
        route->field_24C += route->field_250;
        if (lbl_80349A04 > route->field_250) {
            if (lbl_80349A04 > route->field_24C)
                task->state_19 = 2;
        } else if (((f32)path->field_04 - lbl_80349A0C) < route->field_24C)
            task->state_19 = 2;
        break;
    case 2:
        owner->field_204--;
    default:
        route->saved_stack_100 = 0;
        *(void **)((u8 *)route + 0xE4) = 0;
        *(void **)((u8 *)route + 0xE8) = 0;
        *(void **)((u8 *)route + 0x1C8) = 0;
        route->field_25C = 0;
        route_task_release(task);
        break;
    case 0xFE:
        break;
    }
}
