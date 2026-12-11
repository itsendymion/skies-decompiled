typedef signed short s16;
typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipRouteSegmentEndSlot {
    char pad_00[0x08];
    void *payload_08;
} ShipRouteSegmentEndSlot;

typedef struct ShipRouteSegmentEndRow {
    char pad_00[0x2E];
    s16 state_2E;
    char pad_30[0x0E];
} ShipRouteSegmentEndRow;

typedef struct ShipRouteSegmentEndScreen {
    char pad_00[0xC5C];
    s32 pending_C5C;
} ShipRouteSegmentEndScreen;

extern u8 party_route[];
extern s32 field_after_ship_battle;
extern s32 ship_route_entries_pending;
extern ShipRouteSegmentEndSlot ship_route_table[];
extern s32 ship_route_entry_count;
extern void *ship_scene_camera;
extern s32 player_control_locked;
extern s32 field_menu_allowed;
extern s32 ship_route_entry_index;
extern ShipRouteSegmentEndRow *ship_battle_table;
extern ShipRouteSegmentEndScreen field_script_state;

extern void ship_gauge_windows_shutdown(void);
extern void ship_battle_distribute_results(void);
extern void ship_route_segment_release(void);
extern void ship_party_menu_close(void);
extern void ship_hud_tasks_shutdown(void);
extern void ship_route_file_free(void);
extern void ship_route_entries_free(void);
extern void arena_free_list0_clone(void *payload);
extern void task_release(void *context);
extern void audio_manager_stream_shutdown(void);
extern void fade_restart(void);

static inline void fn_8012A26C_release(void *payload)
{
    if (payload != 0) {
        arena_free_list0_clone(payload);
    }
}

void ship_route_segment_end(void)
{
    s32 i;
    u32 ready;

    ready = *(s32 *)(party_route + 4) >= 500;
    if (ready == 0) {
        field_after_ship_battle = 0;
        return;
    }
    ship_gauge_windows_shutdown();
    ship_battle_distribute_results();
    ship_route_segment_release();
    ship_party_menu_close();
    if (ship_route_entries_pending == 1) {
        ship_hud_tasks_shutdown();
        ship_route_entries_pending = 0;
    }
    ship_route_file_free();
    ship_route_entries_free();
    for (i = 0; i < ship_route_entry_count; i++) {
        if (ship_route_table[i].payload_08 != 0) {
            fn_8012A26C_release(ship_route_table[i].payload_08);
            ship_route_table[i].payload_08 = 0;
        }
    }
    ship_route_entry_count = 0;
    task_release(ship_scene_camera);
    player_control_locked = 0;
    field_menu_allowed = 1;
    audio_manager_stream_shutdown();
    fade_restart();
    field_script_state.pending_C5C = 0;
    if (ship_battle_table[ship_route_entry_index].state_2E != 2) {
        field_after_ship_battle = 1;
    }
}
