typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct StageHandlerFindStage {
    s32 kind_00;
    s32 number_04;
    s8 variant_08;
    u8 pad_09[0xB];
} StageHandlerFindStage;

typedef struct StageHandlerFindFlags {
    u8 pad_00[0xC8];
    u32 flags_C8;
} StageHandlerFindFlags;

typedef struct StageHandlerFindOptions {
    u8 pad_00[6];
    u8 slot_06;
    u8 pad_07[0x11];
    s8 busy_18;
} StageHandlerFindOptions;

typedef struct StageHandlerFindScript {
    s8 name_00[0x10];
    void (*handler_10)(void);
} StageHandlerFindScript;

extern StageHandlerFindStage party_route;
extern StageHandlerFindFlags event_flag_bits;
extern StageHandlerFindOptions script_byte_variables;
extern StageHandlerFindScript lbl_802E2888[];
extern s8 stage_file_path[0x100];
extern const char stage_handler_find_format2[];
extern const char stage_handler_find_format1[];
extern s32 field_after_battle;
extern s32 field_after_ship_battle;
extern s32 player_footprint_points;
extern void *player_actor;
extern void *player_model_file_request;
extern void *field_route_handler;
extern void *task_layer2;
extern void *field_route_task;
extern const char *field_directory;
extern void *stage_file_request;
extern void *field_queued_menu_node_count;
extern void *field_queued_sprite_group_count;
extern void *field_queued_menu_nodes;
extern void *field_queued_sprite_groups;

extern void script_set_variable15(s32 value);
extern void battle_results_begin(void);
extern void task_run_scheduler_pass(void);
extern void sound_request_stop_by_id(s32 mode);
extern void field_mode_setup(void);
extern void ship_battle_scene_reset(void);
extern void sailing_panels_load_model_for_ship(void);
extern s32 ship_route_id_is_500_or_more(void);
extern void *player_model_request(s32 mode);
extern void field_route_default_handler(void);
extern int fn_8025CB24(void *destination, const char *format, ...);
extern int fn_8025EF88(const char *left, const s8 *right);
extern void stage_default_handler(void);
extern void *route_actor_task_spawn(void *owner, void (*handler)(void));
extern void map_cell_clear_last_row(void);
extern void *field_data_request(s8 *name, s32 mode);
extern void world_cell_files_request(void);
extern void *arena_allocate_tracked(u32 size);

/* Looks the stage script handler up by name (null when absent). */
static inline void (*find_handler(const char *name))(void)
{
    StageHandlerFindScript *script;
    s32 index;

    for (index = 0, script = lbl_802E2888; script->name_00[0] != 0; script++, index++) {
        if (fn_8025EF88(name, script->name_00) == 0) {
            return lbl_802E2888[index].handler_10;
        }
    }
    return 0;
}

/* Falls back to the default stage handler; both helpers are inlined into the
 * call argument as in retail. */
static inline void (*select_handler(const char *name))(void)
{
    void (*handler)(void);

    handler = find_handler(name);
    if (handler == 0) {
        handler = stage_default_handler;
    }
    return handler;
}

s32 stage_handler_find(void)
{
    char name[0x10];
    s32 result;

    if ((party_route.kind_00 != 0x83 || party_route.variant_08 != 'e') && field_after_battle == 1) {
        script_set_variable15(10000);
    }
    if ((field_after_battle == 1 || field_after_ship_battle == 1) && (event_flag_bits.flags_C8 & 0x200) == 0 && script_byte_variables.busy_18 == 0) {
        battle_results_begin();
        task_run_scheduler_pass();
        task_run_scheduler_pass();
        result = 4;
    } else {
        if (field_after_battle == 1) {
            sound_request_stop_by_id(2);
        }
        result = 5;
    }
    field_mode_setup();
    ship_battle_scene_reset();
    if (player_footprint_points == 1) {
        sailing_panels_load_model_for_ship();
    }
    if (player_footprint_points != 1 && player_actor == 0 && ship_route_id_is_500_or_more() != 1) {
        player_model_file_request = player_model_request(0);
    } else {
        player_model_file_request = 0;
    }
    field_route_handler = field_route_default_handler;
    if (stage_file_path[0] == 0) {
        fn_8025CB24(name, stage_handler_find_format2, party_route.number_04);
        field_route_task = route_actor_task_spawn(task_layer2, select_handler(name));
        if (party_route.number_04 == 99) {
            party_route.variant_08 = script_byte_variables.slot_06 + 'a';
            map_cell_clear_last_row();
        }
        fn_8025CB24(stage_file_path, stage_handler_find_format1, field_directory, party_route.number_04, party_route.variant_08);
        stage_file_request = field_data_request(stage_file_path, 0);
    } else {
        stage_file_request = 0;
    }
    world_cell_files_request();
    field_queued_menu_node_count = 0;
    field_queued_sprite_group_count = 0;
    field_queued_menu_nodes = arena_allocate_tracked(0xF00);
    field_queued_sprite_groups = arena_allocate_tracked(0x1B8);
    return result;
}
