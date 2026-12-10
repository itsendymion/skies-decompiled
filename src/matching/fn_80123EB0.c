extern void* lbl_80346EC0;

void task_release(void* ptr);

/* Releases the route transition task created by ship_route_transition_task_create (task_release)
   and clears its global. */
void ship_route_transition_release(void) {
    void* ptr = lbl_80346EC0;

    if (ptr != 0) {
        task_release(ptr);
    }

    lbl_80346EC0 = 0;
}
