extern void *window_task_layer;
extern void *task_layer4;

/*
 * Layer-4 root task callback (entry 4 of task_root_callbacks):
 * publishes the running root task in window_task_layer and task_layer4 each pass.
 * Hangs on a null task.
 */
void task_root_layer4(void *value) {
    if (value == 0) {
        for (;;) {
        }
    }
    window_task_layer = value;
    task_layer4 = value;
}
