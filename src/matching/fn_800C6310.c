typedef unsigned char u8;

typedef struct Fn800C6310Object {
    u8 pad_00[0x19];
    u8 status_19;
    u8 pad_1A[0xA];
    void *route_24;
} Fn800C6310Object;

extern void map_object_texture_setup(void *route);
extern int fade_layer_object_shown(void *route);
extern void map_object_step_texture(void *route);
extern void route_task_release_models(Fn800C6310Object *object);

void modlight_object_task(Fn800C6310Object *object)
{
    void *route = object->route_24;

    switch (object->status_19) {
    case 0:
    case 0xFE:
        map_object_texture_setup(route);
        object->status_19 = 1;
        break;
    case 1:
        if (fade_layer_object_shown(route) != 0) {
            map_object_step_texture(route);
        }
        break;
    default:
        route_task_release_models(object);
        break;
    }
}
