extern unsigned char housein2_gate_name[];

extern void route_gate_task(void *arg0, unsigned char *arg1);

/* "housein2" handler (lbl_802E2888): runs the route gate task route_gate_task
   with callback table housein2_gate_name {init, arrive, start, finish, leave, ready}. */
void housein2_handler_task(void *arg0) {
    route_gate_task(arg0, housein2_gate_name);
}
