typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn800D9BA0Task Fn800D9BA0Task;
typedef struct Fn800D9BA0Route Fn800D9BA0Route;
typedef struct Fn800D9BA0Gate Fn800D9BA0Gate;

struct Fn800D9BA0Gate {
    s32 value_00;
};

struct Fn800D9BA0Task {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x06];
    f32 field_20;
    Fn800D9BA0Route *route_24;
};

struct Fn800D9BA0Route {
    u8 pad_00[0x0C];
    f32 field_0C;
    f32 field_10;
    u8 pad_14[0x24];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    u8 pad_44[0xC0];
    f32 x_104;
    f32 y_108;
    f32 z_10C;
    u8 pad_110[0x5A];
    u8 byte_16A;
    u8 byte_16B;
    u8 pad_16C[0xF4];
    Fn800D9BA0Gate *gate_260;
};

typedef struct Fn800D9BA0Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Fn800D9BA0Vec3f;

typedef struct Fn800D9BA0Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Fn800D9BA0Vec3i;

typedef struct Fn800D9BA0Global {
    u8 pad_00[0x38];
    Fn800D9BA0Vec3f position;
} Fn800D9BA0Global;

extern Fn800D9BA0Global *player_actor;
extern s32 player_input_diverted;
extern const f32 lbl_803495C0;
extern const f32 lbl_803495C4;
extern double lbl_803495C8;
extern u8 field_script_state[];

extern void grid_cell_centre(const Fn800D9BA0Vec3f *input,
                        Fn800D9BA0Vec3f *output);
extern void world_cell_centre_position(const Fn800D9BA0Vec3i *input,
                        Fn800D9BA0Vec3f *output);
extern void grid_cell_steps(const Fn800D9BA0Vec3f *input,
                        Fn800D9BA0Vec3i *output);
extern s32 route_marker_proximity_label(Fn800D9BA0Route *route);
extern void route_task_release(Fn800D9BA0Task *task);

void world_cell_marker_task(Fn800D9BA0Task *task) {
    Fn800D9BA0Route *route = task->route_24;
    Fn800D9BA0Vec3i coords;
    Fn800D9BA0Vec3f point;

    coords.x = route->byte_16A;
    coords.y = 0;
    coords.z = route->byte_16B;
    world_cell_centre_position(&coords, &point);

    if (player_actor != 0) {
        grid_cell_steps(&player_actor->position, &coords);
    } else {
        return;
    }

    if (route->gate_260->value_00 != 0) {
        task->state_19 = 0xFF;
    } else if (player_actor == 0) {
        return;
    }

    switch (task->state_19) {
    case 0:
        route->x_104 = route->x_38 - point.x;
        route->y_108 = route->y_3C;
        route->z_10C = route->z_40 - point.z;
        task->field_20 = lbl_803495C0;
        task->state_19++;
        break;
    case 1:
        grid_cell_centre(&player_actor->position, &point);
        route->x_38 = route->x_104 + point.x -
                      lbl_803495C4 * (f32)coords.x;
        route->y_3C = route->y_108;
        route->z_40 = route->z_10C + point.z -
                      lbl_803495C4 * (f32)coords.z;
        if (route_marker_proximity_label(route) != 0) {
            task->state_19++;
        }
        break;
    case 2:
        grid_cell_centre(&player_actor->position, &point);
        route->x_38 = route->x_104 + point.x -
                      lbl_803495C4 * (f32)coords.x;
        route->y_3C = route->y_108;
        route->z_40 = route->z_10C + point.z -
                      lbl_803495C4 * (f32)coords.z;
        route_marker_proximity_label(route);
        if (*(s32 *)(field_script_state + 0x1874) != 1) {
            player_input_diverted = 0;
            task->state_19--;
        }
        break;
    case 0xFF:
        route_task_release(task);
        break;
    }
}
