typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801C5D04Controller {
    char pad_00[0x10];
    s32 *table;
} Fn801C5D04Controller;

typedef struct Fn801C5D04Route {
    char pad_00[0x1c8];
    Fn801C5D04Controller *controller;
} Fn801C5D04Route;

extern const f32 lbl_8034BBE0;
extern f32 lbl_8034BBE8;

f32 route_table_value_fraction_twin(Fn801C5D04Route *route, u32 index) {
    f32 result;
    Fn801C5D04Controller *controller;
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
