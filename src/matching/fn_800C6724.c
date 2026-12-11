typedef unsigned char u8;

typedef struct ToggleObjectTaskWhenOffRoute {
    u8 pad_00[0x100];
    void *resource_100;
} ToggleObjectTaskWhenOffRoute;

typedef struct ToggleObjectTaskWhenOffObject {
    u8 pad_00[0x19];
    u8 status_19;
    u8 pad_1A[0xA];
    ToggleObjectTaskWhenOffRoute *route_24;
} ToggleObjectTaskWhenOffObject;

extern void *map_object_draw_toggle;
extern void texture_cache_register_list(void *resource);
extern void route_object_draw_plain_wrapped(ToggleObjectTaskWhenOffRoute *route);

void toggle_object_task_when_off(ToggleObjectTaskWhenOffObject *object)
{
    ToggleObjectTaskWhenOffRoute *route = object->route_24;

    switch (object->status_19) {
    case 0:
        if (route->resource_100 != 0) {
            texture_cache_register_list(route->resource_100);
        }
        object->status_19 = 1;
        break;
    case 1:
        if (map_object_draw_toggle == 0) {
            route_object_draw_plain_wrapped(route);
        }
        break;
    case 2:
    case 0xFE:
        break;
    }
}
