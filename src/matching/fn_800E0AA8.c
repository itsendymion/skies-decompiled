extern unsigned char housein1_gate_name[];

extern void route_gate_task(void *arg0, unsigned char *arg1);

/* "housein1" handler (lbl_802E2888): runs the route gate task route_gate_task
   with callback table housein1_gate_name (route_gate_init_callback, door_turn_begin_open, route_gate_start_callback,
   door_turn_begin_return, route_gate_leave_callback, door_turn_step). */
void housein1_handler_task(void *arg0) {
    route_gate_task(arg0, housein1_gate_name);
}
