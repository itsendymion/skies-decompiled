typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct RouteCallbackTaskTask RouteCallbackTaskTask;
typedef struct RouteCallbackTaskRoute RouteCallbackTaskRoute;
typedef struct RouteCallbackTaskGroup RouteCallbackTaskGroup;
typedef struct RouteCallbackTaskData RouteCallbackTaskData;
typedef struct RouteCallbackTaskCallback RouteCallbackTaskCallback;
struct RouteCallbackTaskTask { u8 pad_00[0x19]; u8 state_19; u8 pad_1A[0xA]; RouteCallbackTaskRoute *route_24; };
struct RouteCallbackTaskRoute { u8 pad_00[0x1BC]; RouteCallbackTaskCallback *callback_1BC; u8 pad_1C0[8]; RouteCallbackTaskGroup *group_1C8; };
struct RouteCallbackTaskGroup { u8 pad_00[0x10]; RouteCallbackTaskData *data_10; };
struct RouteCallbackTaskData { u32 field_00; u8 pad_04[0x24]; u32 field_28; u32 field_2C; };
struct RouteCallbackTaskCallback { u32 callback_00; u8 pad_04[0x10]; s16 flags_14; };
extern int field_message_post(u32 kind, u32 id, u32 value, u32 callback);
extern int field_record_remove_by_kind_id(u32 kind, u32 id);
extern void route_task_release(RouteCallbackTaskTask *task);
extern int route_callback_bit14(void *unused, void *arg);
void route_callback_task(RouteCallbackTaskTask *task)
{
    RouteCallbackTaskRoute *route = task->route_24;
    RouteCallbackTaskData *data;
    switch (task->state_19) {
    case 0:
        data = route->group_1C8->data_10;
        if (data->field_00 >= 0xB) {
            if (route->callback_1BC != 0) {
                route->callback_1BC->callback_00 = (u32)route_callback_bit14;
                task->state_19 = 1;
                break;
            }
        }
        task->state_19 = 4;
        break;
    case 1:
        {
            RouteCallbackTaskCallback *callback = route->callback_1BC;
            if ((callback->flags_14 & 0x4000) != 0) {
                data = route->group_1C8->data_10;
                field_message_post(2, data->field_2C, 0, data->field_28);
                callback->flags_14 = 0;
                task->state_19 = 2;
            }
        }
        break;
    case 2:
        data = route->group_1C8->data_10;
        field_record_remove_by_kind_id(2, data->field_2C);
        task->state_19 = 3;
    case 3:
        {
            RouteCallbackTaskCallback *callback = route->callback_1BC;
            if ((callback->flags_14 & 0x4000) == 0) task->state_19 = 1;
            callback->flags_14 = 0;
        }
        break;
    case 0xFE:
        break;
    default:
        route_task_release(task);
        break;
    }
}
