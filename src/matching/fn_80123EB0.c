extern void* ship_transition_task;

void task_release(void* ptr);

/* Releases the route transition task created by ship_route_transition_task_create (task_release)
   and clears its global. */
void ship_route_transition_release(void) {
    void* ptr = ship_transition_task;

    if (ptr != 0) {
        task_release(ptr);
    }

    ship_transition_task = 0;
}
