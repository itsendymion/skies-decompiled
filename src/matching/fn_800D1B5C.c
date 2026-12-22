typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct FieldShipActorSetupRender {
    u8 pad_00[0x8];
    void *field_08;
    u8 pad_0C[4];
    u16 field_10;
    u16 field_12;
    u8 pad_14[4];
    f32 *position_18;
    u8 pad_1C[4];
    u32 *angles_20;
} FieldShipActorSetupRender;

typedef struct FieldShipActorSetupModel {
    u8 pad_00[4];
    void *field_04;
} FieldShipActorSetupModel;

typedef struct FieldShipActorSetupRoute {
    u8 pad_000[0xC];
    f32 field_00C;
    f32 field_010;
    u8 pad_014[0x18];
    s32 field_02C;
    u8 pad_030[8];
    f32 x_038;
    f32 y_03C;
    f32 z_040;
    u32 field_044;
    u32 field_048;
    u32 field_04C;
    u8 pad_050[0xC];
    f32 field_05C;
    f32 field_060;
    f32 field_064;
    s32 field_068;
    s32 field_06C;
    s32 field_070;
    u8 pad_074[0x40];
    f32 field_0B4;
    f32 field_0B8;
    f32 field_0BC;
    s32 field_0C0;
    s32 field_0C4;
    s32 field_0C8;
    u8 pad_0CC[0x38];
    f32 field_104;
    f32 field_108;
    f32 field_10C;
    u8 pad_110[0x54];
    f32 field_164;
    u16 field_168;
    u8 pad_16A[0x4E];
    void *field_1B8;
    u8 pad_1BC[4];
    FieldShipActorSetupRender *render_1C0;
    void *field_1C4;
    FieldShipActorSetupModel *model_1C8;
    u8 pad_1CC[0x7C];
    void *field_248;
    u8 pad_24C[0x10];
    void *player_model_25C;
} FieldShipActorSetupRoute;

typedef struct FieldShipActorSetupTask {
    u8 pad_00[0x24];
    FieldShipActorSetupRoute *route_24;
} FieldShipActorSetupTask;

typedef struct FieldShipActorSetupShip {
    f32 value_00;
    s32 field_04;
    u32 flags_08;
    s32 field_0C;
    const char *names_10[4];
} FieldShipActorSetupShip;

typedef struct FieldShipActorSetupFrame {
    u8 pad_00[0x64];
    u32 field_64;
} FieldShipActorSetupFrame;

typedef struct FieldShipActorSetupSight {
    u8 pad_00[0x8];
    s32 field_08;
} FieldShipActorSetupSight;

extern char lbl_802B14D8[];
extern char lbl_802B14E4[];
extern char lbl_802B14F0[];
extern char lbl_802B14FC[];
extern char lbl_802B1508[];
extern char lbl_802B1514[];
extern char lbl_802B1520[];
extern char field_ship_actor_setup_message1[];
extern char field_ship_actor_setup_message2[];

static f32 ship_push_velocity[3] = { 0.0f, 0.0f, 0.0f };
static f32 ship_collision_offset[3] = { 0.0f, 0.0f, 0.0f };
static f32 lbl_802E1130[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
static FieldShipActorSetupShip bridge_ship_records[17] = {
    { 3.0f, 0x00, 0xFFFFFFFF, 0x46, { 0, 0, 0, 0 } },
    { 3.0f, 0x00, 0xFFFFFFFF, 0x47, { 0, 0, 0, 0 } },
    { 3.0f, 0x00, 0xFFFFFFFF, 0x49, { 0, 0, 0, 0 } },
    { 3.0f, 0x00, 0xFFFFFFFF, 0x4B, { 0, 0, 0, 0 } },
    { 4.0f, 0x00, 0x00050005, 0x40, { lbl_802B14D8, 0, 0, 0 } },
    { 4.0f, 0x00, 0x00050005, 0x41, { lbl_802B14E4, 0, 0, 0 } },
    { 4.0f, 0x00, 0x0005000A, 0x42, { lbl_802B14F0, 0, 0, 0 } },
    { 4.0f, 0x04, 0x00050005, 0x41, { lbl_802B14E4, 0, 0, 0 } },
    { 4.0f, 0x05, 0x0005000A, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x0D, 0x0005000A, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x3F, 0x0005000A, 0x46, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x3F, 0x0005000A, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x00, 0xFFFFFFFF, 0x42, { 0, 0, 0, 0 } },
    { 4.0f, 0x3F, 0x0005000A, 0x42, { lbl_802B1520, 0, 0, 0 } },
    { 4.0f, 0x3F, 0x0005000A, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x3F, 0x0005000A, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x3F, 0x0005000A, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
};
static f32 lbl_802E1374[8][3] = {
    { 16.0f, 16.0f, 0.0f },
    { 16.0f, 16.0f, 32.0f },
    { -16.0f, 16.0f, 32.0f },
    { -16.0f, 16.0f, 0.0f },
    { 16.0f, -16.0f, 0.0f },
    { 16.0f, -16.0f, 32.0f },
    { -16.0f, -16.0f, 32.0f },
    { -16.0f, -16.0f, 0.0f },
};

extern s8 script_byte_variables[];
extern f32 world_map_warp_position[3];
extern FieldShipActorSetupFrame field_persistent_state;
extern u8 player_floor_probe_offsets[];
extern f32 ship_barrier_normal[3];
extern FieldShipActorSetupSight floor_mesh_id_pair;
extern s32 player_ship_placed;
extern s32 world_map_warp_pending;
extern s32 player_input_diverted;
extern s32 player_is_ship;
extern s16 ship_slide_surface_flags;
extern s16 floor_encounter_zone;
extern f32 ship_barrier_distance;
extern s32 worldmap_camera_view;

extern void debug_print_compiled_out(const char *format, ...);
extern void field_camera_task_create(void);
extern void sailing_panels_create_for_ship(s8 value);
extern void *ground_probe_state_new(u32 first, u32 second, s32 kind);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern FieldShipActorSetupRender *collision_list_new_box(const void *vertices);
extern void collision_list_update_world(FieldShipActorSetupRender *render);
extern void player_apply_route_command(FieldShipActorSetupRoute *route);
extern void actor_entry_table_build(FieldShipActorSetupRoute *route);
extern void *arena_allocate_tracked(s32 size);
extern void actor_script_state_create(FieldShipActorSetupTask *task);
extern void script_handler_install(FieldShipActorSetupRoute *route, s32 kind, void *callback);
extern void field_ship_motion_init(void);
extern void route_callback_copy_heading(void);

s32 field_ship_actor_setup(FieldShipActorSetupTask *task) {
    FieldShipActorSetupRoute *route = task->route_24;
    FieldShipActorSetupShip *ship;
    s32 index;

    player_input_diverted = 0;
    if (player_ship_placed != 1) {
        route->z_040 = 3.4028235e38f;
        route->y_03C = 3.4028235e38f;
        route->x_038 = 3.4028235e38f;
    }
    route->field_104 = route->x_038;
    route->field_108 = route->y_03C;
    route->field_10C = route->z_040;

    index = script_byte_variables[6];
    if ((u32)index >= 17) {
        debug_print_compiled_out(field_ship_actor_setup_message1, index);
        return 0;
    }
    ship = &bridge_ship_records[index];

    if (world_map_warp_pending != 0) {
        route->x_038 = world_map_warp_position[0];
        route->y_03C = world_map_warp_position[1];
        route->z_040 = world_map_warp_position[2];
        world_map_warp_pending = 0;
    }
    route->field_04C = 0;
    route->field_044 = 0;
    route->field_048 = field_persistent_state.field_64;
    field_camera_task_create();
    sailing_panels_create_for_ship((ship->field_04 >> 4) & 1);
    route->field_1B8 = ground_probe_state_new(0xFFFF, 0xFFFF, 4);
    words_copy_block(player_floor_probe_offsets, lbl_802E1130, 0x24);
    route->render_1C0 = collision_list_new_box(lbl_802E1374);
    route->render_1C0->field_10 = 0x8000;
    route->render_1C0->field_12 = 0x2F;
    route->render_1C0->field_08 = route->model_1C8->field_04;
    route->render_1C0->position_18[0] = route->x_038;
    route->render_1C0->position_18[1] = route->y_03C;
    route->render_1C0->position_18[2] = route->z_040;
    route->render_1C0->angles_20[0] = route->field_044;
    route->render_1C0->angles_20[1] = route->field_048;
    route->render_1C0->angles_20[2] = route->field_04C;
    collision_list_update_world(route->render_1C0);
    player_apply_route_command(route);

    player_is_ship = 1;
    ship_slide_surface_flags = 0;
    floor_encounter_zone = 0;
    route->field_0BC = 0.0f;
    route->field_0B8 = 0.0f;
    route->field_0B4 = 0.0f;
    route->field_0C8 = 0;
    route->field_0C4 = 0;
    route->field_0C0 = 0;
    route->field_164 = 0.0f;
    route->field_064 = 0.0f;
    route->field_060 = 0.0f;
    route->field_05C = 0.0f;
    route->field_070 = 0;
    route->field_06C = 0;
    route->field_068 = 0;
    ship_barrier_normal[2] = 0.0f;
    ship_barrier_normal[1] = 0.0f;
    ship_barrier_normal[0] = 0.0f;
    ship_barrier_distance = -1.0f;
    actor_entry_table_build(route);
    if (route->player_model_25C == 0) {
        debug_print_compiled_out(field_ship_actor_setup_message2);
    }
    route->field_248 = 0;
    worldmap_camera_view = 0;
    route->field_168 = 0;
    floor_mesh_id_pair.field_08 = -1;
    route->field_1C4 = arena_allocate_tracked(0x18);
    route->field_02C = 1;
    route->field_00C = -1000.0f;
    route->field_010 = -1200.0f;
    actor_script_state_create(task);
    script_handler_install(route, 0, field_ship_motion_init);
    script_handler_install(route, 0xD, route_callback_copy_heading);
    return 1;
}
