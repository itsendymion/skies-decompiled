typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteTableValueFractionTwinController {
    char pad_00[0x10];
    s32 *table;
} RouteTableValueFractionTwinController;

typedef struct RouteTableValueFractionTwinRoute {
    char pad_00[0x1c8];
    RouteTableValueFractionTwinController *controller;
} RouteTableValueFractionTwinRoute;

extern const f32 lbl_8034BBE0;
extern f32 lbl_8034BBE8;

f32 route_table_value_fraction_twin(RouteTableValueFractionTwinRoute *route, u32 index) {
    f32 result;
    RouteTableValueFractionTwinController *controller;
    s32 *table;
    s32 valid;

    result = lbl_8034BBE0;
    valid = 0;
    if (route != 0) {
        controller = route->controller;
        if (controller != 0) {
            table = controller->table;
            if (table != 0 && (u32)table[0] > index) {
                valid = 1;
            }
        }
    }

    if (valid != 0) {
        controller = route->controller;
        table = controller->table;
        result = (f32)table[index + 1] / lbl_8034BBE8;
    }

    return result;
}
