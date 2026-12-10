extern int save_requested;
extern int save_at_world_map;

/* Requests the route transition task (ship_field_to_battle_transition_task). Flag save_at_world_map = 1
   makes its state 3 pass the fixed value 0x3C. */
void ship_route_transition_request_fixed(void) {
    save_requested = 1; /* transition requested */
    save_at_world_map = 1;
}
