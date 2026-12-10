typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteController RouteController;
typedef struct RouteControllerRecord RouteControllerRecord;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    RouteObject *route_24;
};

struct RouteControllerRecord {
    u32 ready_00;
    u8 pad_04[0x24];
    s32 value_28;
};

struct RouteController {
    u8 pad_00[0x10];
    RouteControllerRecord *record_10;
    RouteControllerRecord *record_14;
    u8 pad_18[0x04];
    RouteControllerRecord *record_1C;
};

struct RouteObject {
    u8 pad_00[0x38];
    f32 position_x;
    f32 position_y;
    f32 position_z;
    u8 pad_44[0x134];
    u16 selector_178;
    u8 pad_17A[0x06];
    s32 timer_180;
    u8 pad_184[0x44];
    RouteController *controller_1C8;
    u8 pad_1CC[0x30];
    s16 pending_1FC;
    s16 pending_1FE;
    s16 child_index_200;
    u8 pad_202[0x04];
    s16 pending_206;
};

extern void lobbed_burst_part_task(RouteTask *task);
extern void lobbed_projectile_task(RouteTask *task);
extern s32 fade_layer_object_shown(RouteObject *route);
extern RouteTask *route_task_spawn_with_object(void *allocator, void *kind, u16 selector,
                              void *backref);
extern void route_task_release(RouteTask *task);
extern void bound_sfx_start(s32 value_08, u8 value_0c, u8 value_0d, signed char value_18,
                        void *field_2c, f32 value_1c, f32 value_20,
                        f32 value_24, f32 value_28);
extern const f32 lbl_803492DC;
extern const f32 lbl_803492EC;

void lobber_task(RouteTask *task) {
    RouteObject *route = task->route_24;
    u8 state = task->state_19;

    switch (state) {
    case 0:
    case 0xFE:
        {
            s32 ready = 0;
            RouteController *controller = route->controller_1C8;

            if (controller != 0 && controller->record_10->ready_00 >= 0x0E &&
                controller->record_14->ready_00 >= 0x0C &&
                controller->record_1C->ready_00 >= 6) {
                ready = 1;
            }
            task->state_19 = ready == 0 ? 3 : 1;
        }
        break;
    case 1:
        route->timer_180 = route->controller_1C8->record_10->value_28;
        task->state_19 = 2;
        /* fall through */
    case 2:
        if (fade_layer_object_shown(route) != 0) {
            s32 value = route->timer_180;

            if (value > 0) {
                value--;
            }
            route->timer_180 = value;
            if (value <= 0) {
                if (route->pending_1FC == 0 && route->pending_1FE == 0 &&
                    route->pending_206 == 0) {
                    s32 i;

                    task->state_19 = 1;
                    for (i = 0; i < 3; i++) {
                        RouteTask *child = route_task_spawn_with_object(
                            task, (void *)lobbed_burst_part_task, route->selector_178,
                            (void *)route->controller_1C8);

                        if (child != 0 && child->route_24 != 0) {
                            child->route_24->position_x = route->position_x;
                            child->route_24->position_y = route->position_y;
                            child->route_24->position_z = route->position_z;
                            child->route_24->child_index_200 = (s16)i;
                            route->pending_1FC++;
                            if (i == 0) {
                                bound_sfx_start(1, 5, 7, 0, child, lbl_803492DC,
                                            lbl_803492DC, lbl_803492DC, lbl_803492EC);
                            }
                        }
                    }

                    {
                        RouteTask *child = route_task_spawn_with_object(
                            task, (void *)lobbed_projectile_task, route->selector_178,
                            (void *)route->controller_1C8);
                        if (child != 0 && child->route_24 != 0) {
                            route->pending_1FE++;
                        }
                    }
                } else {
                    route->timer_180 = 1;
                }
            }
        }
        break;
    case 4:
    case 0xFF:
        route_task_release(task);
        break;
    default:
        break;
    }
}
