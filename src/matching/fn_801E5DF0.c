typedef struct RouteObjectDrawWithTexturesResource {
    void* field_00;
    void* field_04;
} RouteObjectDrawWithTexturesResource;

typedef struct RouteObjectDrawWithTexturesRouteObject {
    char pad_000[0x100];
    RouteObjectDrawWithTexturesResource* resource_100;
} RouteObjectDrawWithTexturesRouteObject;

extern void route_object_draw_animated_model(RouteObjectDrawWithTexturesRouteObject* route, int arg1, void* arg2);

void route_object_draw_with_textures(RouteObjectDrawWithTexturesRouteObject* route) {
    RouteObjectDrawWithTexturesResource* resource = route->resource_100;
    void* value;

    if (resource != 0) {
        value = resource->field_04;
    } else {
        value = 0;
    }
    route_object_draw_animated_model(route, 0, value);
}
