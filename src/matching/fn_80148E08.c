typedef signed int s32;

extern s32 ship_route_pending;
extern s32 ship_party_menu_active;
extern s32 ship_selected_route;
extern void *ship_scene_buffer;

extern void *arena_allocate_counted_flagged_list0(s32 heap, s32 size);

/* Resets scene globals and allocates the ship_scene_buffer buffer. */
void ship_route_scene_reset_globals(void) {
    ship_route_pending = -1;
    ship_party_menu_active = 0;
    ship_scene_buffer = arena_allocate_counted_flagged_list0(0xF00, 4);
    ship_selected_route = 0;
}
