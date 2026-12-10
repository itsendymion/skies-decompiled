extern int save_requested;
extern int save_at_world_map;

/* Requests the route transition task (ship_field_to_battle_transition_task). With save_at_world_map = 0
   it uses the signed byte script_byte_variables[0x2C]. */
void ship_route_transition_request_stored(void) {
    save_requested = 1; /* transition requested */
    save_at_world_map = 0;
}
