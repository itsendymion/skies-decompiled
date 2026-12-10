extern void ship_fade_overlay_request_shutdown(void);
extern void ship_menu_panel_request_finish(void);
extern void ship_third_panel_request_finish(void);
extern void ship_grid_panel_request_finish(void);
extern void ship_rank_panel_request_finish(void);
extern void ship_party_panel_request_shutdown(void);
extern void ship_name_caption_request_shutdown(void);
extern void ship_battle_list_request_shutdown(void);
extern void ship_command_wheel_request_shutdown(void);
extern void ship_status_gauge_request_shutdown(void);
extern void ship_gauge_group_release_resources(void);

void ship_hud_tasks_shutdown(void) {
    ship_fade_overlay_request_shutdown();
    ship_menu_panel_request_finish();
    ship_third_panel_request_finish();
    ship_grid_panel_request_finish();
    ship_rank_panel_request_finish();
    ship_party_panel_request_shutdown();
    ship_name_caption_request_shutdown();
    ship_battle_list_request_shutdown();
    ship_command_wheel_request_shutdown();
    ship_status_gauge_request_shutdown();
    ship_gauge_group_release_resources();
}
