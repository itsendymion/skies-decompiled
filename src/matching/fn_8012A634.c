typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef unsigned char u8;

typedef struct ShipBattleSceneResetEntry {
    void *route_0;
    u8 pad_04[0x10];
} ShipBattleSceneResetEntry;

typedef struct ShipBattleSceneResetSlot {
    s32 field_00;
    s32 field_04;
    void *payload_08;
    s32 field_0C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
} ShipBattleSceneResetSlot;

typedef struct ShipBattleSceneResetTask {
    u8 pad_00[0x24];
    s32 *state_24;
} ShipBattleSceneResetTask;

extern u8 party_route[];
extern u32 event_flag_bits[];
extern ShipBattleSceneResetEntry ship_crew_entries[];
extern ShipBattleSceneResetSlot ship_route_table[];
extern s8 script_byte_variables[];
extern char ship_route_entries_file[];

extern void *ship_route_entry;
extern s32 party_ship_id;
extern s32 enemy_ship_id;
extern f32 ship_battle_clock;
extern f32 ship_battle_previous_clock;
extern f32 ship_battle_clock_rate;
extern s32 ship_turn_counter;
extern s32 ship_rounds_elapsed;
extern s32 ship_round_counter;
extern s32 ship_route_entry_index;
extern ShipBattleSceneResetTask *ship_scene_camera;
extern s32 ship_orders_pending;
extern s32 ship_route_record_count;
extern s32 ship_route_timeline_idle;
extern s32 ship_round_running;
extern s32 ship_rounds_per_turn;
extern s32 ship_crew_entry_count;
extern s32 ship_pending_route;
extern s32 ship_route_entry_count;
extern void *player_task;
extern void *player_actor;
extern s32 ship_route_mode;
extern void *task_layer6;

extern void pad_rows_reset(void);
extern void ship_route_scene_reset_globals(void);
extern void ship_route_file_load(void);
extern void field_camera_task_create(void);
extern void ship_scripted_camera(void);
extern ShipBattleSceneResetTask *task_create_after_parent(void *manager, void (*callback)(void));
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void ship_battle_allocate_state(void);
extern void ship_route_owners_init(void);
extern void field_data_load_sync(char *path, s32 flags);
extern void task_run_scheduler_pass(void);

static inline s32 route_active(s32 route_id)
{
    return route_id >= 500;
}

void ship_battle_scene_reset(void)
{
    s32 active = route_active(*(s32 *)(party_route + 4));
    u32 i;
    u32 flag;

    if (active == 0) {
        return;
    }
    pad_rows_reset();
    ship_route_entry = 0;
    party_ship_id = 0;
    enemy_ship_id = -1;
    ship_battle_clock = 0.0f;
    ship_battle_previous_clock = -1.0f;
    ship_battle_clock_rate = 0.0f;
    ship_turn_counter = 0;
    ship_rounds_elapsed = 0;
    ship_round_counter = 0;
    ship_route_entry_index = 0;
    ship_scene_camera = 0;
    ship_orders_pending = 0;
    ship_route_record_count = 0;
    ship_route_timeline_idle = 1;
    ship_round_running = 0;
    ship_route_scene_reset_globals();
    ship_route_file_load();
    ship_rounds_per_turn = 0;
    for (i = 0x408; i < 0x40E; i++) {
        flag = event_flag_bits[i >> 5] & (1 << (i & 0x1F));
        flag = flag != 0;
        if (flag) {
            ship_rounds_per_turn++;
        }
    }
    ship_crew_entry_count = 0;
    for (i = 0; i < 8; i++) {
        ship_crew_entries[i].route_0 = 0;
    }
    ship_pending_route = -1;
    ship_route_entry_count = 0;
    for (i = 0; i < 4; i++) {
        ship_route_table[i].field_00 = 0;
        ship_route_table[i].field_04 = 0;
        ship_route_table[i].payload_08 = 0;
        ship_route_table[i].field_0C = 0;
        ship_route_table[i].field_10 = 0;
        ship_route_table[i].field_14 = 0;
        ship_route_table[i].field_18 = 0;
        ship_route_table[i].field_1C = 0;
        ship_route_table[i].field_20 = 0;
        ship_route_table[i].field_24 = 0;
        ship_route_table[i].field_28 = 0;
        ship_route_table[i].field_2C = 0;
        ship_route_table[i].field_30 = 0;
        ship_route_table[i].field_34 = 0;
        ship_route_table[i].field_38 = 0;
        ship_route_table[i].field_3C = 0;
        ship_route_table[i].field_40 = 0;
        ship_route_table[i].field_44 = 0;
        ship_route_table[i].field_48 = 0;
        ship_route_table[i].field_4C = 0;
        ship_route_table[i].field_50 = 0;
        ship_route_table[i].field_54 = 0;
        ship_route_table[i].field_58 = 0;
        ship_route_table[i].field_5C = 0;
    }
    player_task = 0;
    script_byte_variables[0x101] = 0;
    script_byte_variables[0x100] = 0;
    script_byte_variables[0x107] = 0;
    script_byte_variables[0x108] = 0;
    script_byte_variables[0x109] = 0;
    script_byte_variables[0x10B] = 0;
    script_byte_variables[0x10D] = 0;
    player_actor = 0;
    ship_route_mode = 0;
    field_camera_task_create();
    ship_scene_camera = task_create_after_parent(task_layer6, ship_scripted_camera);
    ship_scene_camera->state_24 = arena_allocate_counted_flagged_list0(1, 0x70);
    ship_scene_camera->state_24[0] = 0;
    ship_scene_camera->state_24[2] = 1;
    ship_battle_allocate_state();
    ship_route_owners_init();
    field_data_load_sync(ship_route_entries_file, 0x7FFF);
    task_run_scheduler_pass();
}
