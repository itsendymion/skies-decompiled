typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct WorldCellDomeTaskTask WorldCellDomeTaskTask;
typedef struct WorldCellDomeTaskRoute WorldCellDomeTaskRoute;
typedef struct WorldCellDomeTaskGlobal WorldCellDomeTaskGlobal;
typedef struct WorldCellDomeTaskGate WorldCellDomeTaskGate;

struct WorldCellDomeTaskGate {
    s32 value_00;
};

struct WorldCellDomeTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    WorldCellDomeTaskRoute *route_24;
};

struct WorldCellDomeTaskRoute {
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
    WorldCellDomeTaskGate *field_260;
};

struct WorldCellDomeTaskGlobal {
    u8 pad_00[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
};

typedef struct WorldCellDomeTaskVec3f {
    f32 x;
    f32 y;
    f32 z;
} WorldCellDomeTaskVec3f;

typedef struct WorldCellDomeTaskVec3i {
    s32 x;
    s32 y;
    s32 z;
} WorldCellDomeTaskVec3i;

extern WorldCellDomeTaskGlobal *player_actor;
extern s32 dome_ripple_cooldown;
extern u16 ship_slide_surface_flags;
extern f32 view_near;
extern f32 fog_near;
extern f32 fog_far;
extern const f32 lbl_803495C4;
extern const double lbl_803495C8;
extern const f32 lbl_803495D0;
extern const f32 lbl_803495D4;

extern void grid_cell_centre(const WorldCellDomeTaskVec3f *input,
                        WorldCellDomeTaskVec3f *output);
extern void world_cell_centre_position(const WorldCellDomeTaskVec3i *input,
                        WorldCellDomeTaskVec3f *output);
extern void grid_cell_steps(const WorldCellDomeTaskVec3f *input,
                        WorldCellDomeTaskVec3i *output);
extern void radial_mesh_task(WorldCellDomeTaskTask *task);
extern void radial_mesh_set_output_value(WorldCellDomeTaskRoute *route, void *value);
extern void clip_planes_push(void);
extern void clip_planes_pop(void);
extern void world_dome_ripple_spawn(WorldCellDomeTaskTask *task);
extern void view_set_near_far(f32 first, f32 second);

void world_cell_dome_task(WorldCellDomeTaskTask *task) {
    WorldCellDomeTaskRoute *route = task->route_24;
    WorldCellDomeTaskVec3i coords;
    WorldCellDomeTaskVec3f point;

    coords.x = route->byte_16A;
    coords.y = 0;
    coords.z = route->byte_16B;
    world_cell_centre_position(&coords, &point);

    if (player_actor != 0) {
        grid_cell_steps((const WorldCellDomeTaskVec3f *)&player_actor->x_38,
                    &coords);
    } else {
        return;
    }

    if (route->field_260->value_00 != 0) {
        task->state_19 = 0xFF;
    } else if (player_actor == 0) {
        return;
    }

    clip_planes_push();
    fog_near = view_near;
    fog_far = lbl_803495D0;
    view_set_near_far(view_near, lbl_803495D0);

    if (dome_ripple_cooldown != 0) {
        --dome_ripple_cooldown;
    } else if ((ship_slide_surface_flags & 0x7F00) == 0x0D00 &&
               task->state_19 != 0xFF) {
        world_dome_ripple_spawn(task);
        dome_ripple_cooldown = 15;
    }

    switch (task->state_19) {
    case 0:
        route->x_38 -= point.x;
        route->z_40 -= point.z;
        route->x_104 = route->x_38;
        route->y_108 = route->y_3C;
        route->z_10C = route->z_40;
        route->field_0C = lbl_803495D4;
        route->field_10 = lbl_803495D0;
        radial_mesh_task(task);
        radial_mesh_set_output_value(route, (void *)0xFF40D060);
        break;
    default:
        grid_cell_centre((const WorldCellDomeTaskVec3f *)&player_actor->x_38,
                    &point);
        route->x_38 = route->x_104 + point.x -
                      lbl_803495C4 * coords.x;
        route->y_3C = route->y_108;
        route->z_40 = route->z_10C + point.z -
                      lbl_803495C4 * coords.z;
        radial_mesh_task(task);
        break;
    case 0xFF:
        radial_mesh_task(task);
        break;
    }

    clip_planes_pop();
}
