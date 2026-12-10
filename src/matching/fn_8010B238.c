extern void motscpt_route_task(void* object);

/* "doorwall" handler (lbl_802E2888): runs the "motscpt" state machine motscpt_route_task. */
void doorwall_handler_task(void* object) {
    motscpt_route_task(object);
}
