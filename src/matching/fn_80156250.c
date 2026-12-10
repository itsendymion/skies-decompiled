typedef signed int s32;

extern s32 ship_route_frame;
extern void *route_owners[2];
extern void ship_effect_slot_start_deferred(void *object);
extern void ship_model_loader_finish_when_ready(void);
extern void ship_roll_frame_effect_flags(void);
extern void ship_subsystem_hook_refresh_empty(void);
extern void ship_combination_queue_step(void);

void ship_route_refresh_frame(void) {
    ship_route_frame++;
    ship_roll_frame_effect_flags();
    ship_effect_slot_start_deferred((char *)route_owners[0] + 0x604);
    ship_effect_slot_start_deferred((char *)route_owners[1] + 0x604);
    ship_combination_queue_step();
    ship_subsystem_hook_refresh_empty();
    ship_model_loader_finish_when_ready();
}
