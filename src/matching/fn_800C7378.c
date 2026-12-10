extern void route_task_release(void *task);

void route_task_release_forward(void *task) {
    route_task_release(task);
}
