typedef float f32;
typedef int s32;
typedef unsigned char u8;

typedef struct RouteInitObject {
    char pad_00[0x4];
    s32 state_04;
    s32 active_08;
    f32 value_0C;
    f32 value_10;
    s32 index_14;
    s32 count_18;
    char pad_1C[0x10];
    s32 mode_2C;
    s32 unk_30;
    s32 unk_34;
    char pad_38[0x18];
    f32 x_50;
    f32 y_54;
    f32 z_58;
    char pad_5C[0x134];
    f32 frame_190;
    char pad_194[0x14];
    f32 speed_1A8;
} RouteInitObject;

typedef struct RouteTask {
    char pad_00[0x18];
    u8 flags_18;
    char pad_19[0x0B];
    RouteInitObject* route_24;
    char pad_28[0x18];
    RouteInitObject route_40;
} RouteTask;

extern f32 lbl_8034BC00;
extern f32 lbl_8034BC04;
extern f32 lbl_8034BC08;
extern f32 lbl_8034BC0C;

extern RouteTask* task_create_payload_after_parent(void* allocator, void* kind, s32 size);

/*
 * Creates a child task of `allocator` (the parent task) with callback `kind`
 * and a 0x270-byte payload at +0x40, sets flag bit 1 and applies the
 * route_motion_record_init route-motion defaults to the payload.
 */
RouteTask* route_actor_task_spawn(void* allocator, void* kind) {
    RouteTask* task;
    RouteInitObject* route;
    f32 speed;
    f32 value_10;
    f32 value_0C;
    f32 zero;
    s32 one;
    s32 unk34;
    s32 unk30;
    s32 clear;
    s32 index;

    task = task_create_payload_after_parent(allocator, kind, 0x270);
    /* lbl_8034BC00 is 1.0f despite the local's name. */
    zero = lbl_8034BC00;
    index = -1;
    /* The task allocation is not null-checked. */
    task->flags_18 |= 1;
    clear = 0;
    unk30 = 8;
    unk34 = 6;
    one = 1;
    task->route_24 = &task->route_40;
    value_0C = lbl_8034BC04;
    route = task->route_24;
    value_10 = lbl_8034BC08;
    route->z_58 = zero;
    speed = lbl_8034BC0C;
    route->y_54 = zero;
    route->x_50 = zero;
    route->frame_190 = zero;
    route->index_14 = index;
    route->count_18 = clear;
    route->unk_30 = unk30;
    route->unk_34 = unk34;
    route->mode_2C = one;
    route->state_04 = one;
    route->value_0C = value_0C;
    route->value_10 = value_10;
    route->active_08 = clear;
    route->frame_190 = zero;
    route->speed_1A8 = speed;

    return task;
}
