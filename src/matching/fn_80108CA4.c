struct RouteTask;

extern void route_following_task(struct RouteTask *task);

void route_following_task_forward(struct RouteTask *task) {
    route_following_task(task);
}
