typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

typedef struct FieldModeSetupState {
    s32 field_00;
    s32 route_id_04;
    s8 route_letter_08;
    u8 pad_09[0xB];
} FieldModeSetupState;

extern FieldModeSetupState party_route;
extern u8 script_byte_variables[];
extern u8 field_stage_path[];
extern u8 stage_file_path[];
extern u8 lbl_8030A3D4[];
extern char field_stage_path_format[];

extern void *field_message_window_task;
extern s32 player_control_locked;
extern s32 field_menu_allowed;
extern s32 player_actor;
extern s32 encounter_gate;
extern s32 field_leave_to_title;
extern char *field_directory;
__declspec(section ".sdata") extern u8 uv_manager[];
extern u8 warp_name[];

extern void collision_pool_table_reset(void);
extern void texture_slot_manager_create(void *arg0, s32 arg1);
extern void field_message_queue_allocate(s32 arg0);
extern void *message_window_create_task(void);
extern void ship_route_transition_task_create(void);
extern void field_menu_create_opener_task(void);
extern void field_owner_table_reset(void);
extern unsigned int OSGetTick(void);
extern void game_srand(s32 value);
extern void scene_light_set_defaults(void);
extern void route_command_reset(void);
extern void fade_restart_with_idle_dimmer(void);
extern void stage_class_from_table(void);
extern void fn_8025CB24(char *dst, char *fmt, ...);
extern void camera_request_clear(void);
extern void field_script_runtime_init(void);
extern void field_script_load(void *path);
extern void encounter_files_load(void);

void field_mode_setup(void) {
    collision_pool_table_reset();
    texture_slot_manager_create(uv_manager, 0x80);
    field_message_queue_allocate(0x100);
    field_message_window_task = message_window_create_task();
    ship_route_transition_task_create();
    field_menu_create_opener_task();
    player_control_locked = 1;
    field_menu_allowed = 0;
    field_owner_table_reset();
    game_srand((s32)OSGetTick());
    warp_name[0] = 0;
    scene_light_set_defaults();
    player_actor = 0;
    encounter_gate = 0;
    route_command_reset();
    field_leave_to_title = 0;
    fade_restart_with_idle_dimmer();
    stage_class_from_table();

    if (party_route.route_id_04 == 0x63) {
        party_route.route_letter_08 = script_byte_variables[6] + 0x61;
    }

    fn_8025CB24(
        (char *)field_stage_path,
        field_stage_path_format,
        field_directory,
        party_route.route_id_04,
        party_route.route_letter_08);

    stage_file_path[0] = 0;
    lbl_8030A3D4[0] = 0;
    camera_request_clear();
    field_script_runtime_init();
    field_script_load(field_stage_path);
    encounter_files_load();
}
