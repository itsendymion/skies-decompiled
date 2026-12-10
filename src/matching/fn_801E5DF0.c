typedef struct Resource801E5DF0 {
    void* field_00;
    void* field_04;
} Resource801E5DF0;

typedef struct RouteObject801E5DF0 {
    char pad_000[0x100];
    Resource801E5DF0* resource_100;
} RouteObject801E5DF0;

extern void route_object_draw_animated_model(RouteObject801E5DF0* route, int arg1, void* arg2);

void route_object_draw_with_textures(RouteObject801E5DF0* route) {
    Resource801E5DF0* resource = route->resource_100;
    void* value;

    if (resource != 0) {
        value = resource->field_04;
    } else {
        value = 0;
    }
    route_object_draw_animated_model(route, 0, value);
}
