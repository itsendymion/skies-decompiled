extern void ship_gauge_group_load_resources(void);
extern void ship_status_gauge_create_task(void);
extern void ship_command_wheel_create_task(void);
extern void ship_battle_list_create_task(void);
extern void ship_name_caption_create_task(void);
extern void ship_party_panel_create(void);
extern void ship_rank_panel_create_task(void);
extern void ship_grid_panel_create_task(void);
extern void ship_third_panel_create_task(void);
extern void ship_menu_panel_create_task(void);
extern void ship_fade_overlay_create_task(void);

void ship_hud_tasks_create(void) {
    ship_gauge_group_load_resources();
    ship_status_gauge_create_task();
    ship_command_wheel_create_task();
    ship_battle_list_create_task();
    ship_name_caption_create_task();
    ship_party_panel_create();
    ship_rank_panel_create_task();
    ship_grid_panel_create_task();
    ship_third_panel_create_task();
    ship_menu_panel_create_task();
    ship_fade_overlay_create_task();
}
