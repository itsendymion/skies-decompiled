extern unsigned char lbl_802B1718[];

extern void route_gate_task(void *arg0, unsigned char *arg1);

/* "housein2" handler (lbl_802E2888): runs the route gate task route_gate_task
   with callback table lbl_802B1718 {init, arrive, start, finish, leave, ready}. */
void housein2_handler_task(void *arg0) {
    route_gate_task(arg0, lbl_802B1718);
}
