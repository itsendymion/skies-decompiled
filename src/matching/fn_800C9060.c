extern unsigned char *route_manager;

/* Moves the route-manager task (route_manager_create) to state 2, which releases
 * all slots in route_manager_task and then ends the task. */
void route_manager_request_end(void) {
    route_manager[0x19] = 2;
}
