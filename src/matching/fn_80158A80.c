typedef unsigned char u8;

extern void *ship_gauge_texture_file;
extern void *ship_battle_model;
extern void *ship_gauge_texture_list;
extern void *ship_gauge_textures;
extern void *ship_gauge_window_tasks[8];

extern void ship_party_panel_request_shutdown(void);
extern void task_run_scheduler_pass(void);
extern void texture_cache_release_list(void *resource, int mode);
extern void arena_free_list0_clone(void *resource);

void ship_gauge_windows_shutdown(void) {
    int i;

    ship_battle_model = 0;
    ship_gauge_textures = 0;
    ship_party_panel_request_shutdown();

    for (i = 0; i < 8; i++) {
        if (ship_gauge_window_tasks[i] != 0) {
            *((u8 *)ship_gauge_window_tasks[i] + 0x19) = 2;
        }
    }

    task_run_scheduler_pass();
    task_run_scheduler_pass();
    task_run_scheduler_pass();
    task_run_scheduler_pass();
    task_run_scheduler_pass();
    task_run_scheduler_pass();

    if (ship_gauge_texture_file != 0) {
        texture_cache_release_list(ship_gauge_texture_list, 1);
        ship_gauge_texture_list = 0;
        arena_free_list0_clone(ship_gauge_texture_file);
        ship_gauge_texture_file = 0;
    }
}
