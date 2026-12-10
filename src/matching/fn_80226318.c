extern void *task_layer8;
extern void *task_layer5;
extern void *task_layer5_task;

/*
 * Callback of the child task that task_reset_with_layer_task (alternate configuration)
 * creates: publishes it as the layer 5/8 parents task_layer5_task, task_layer8
 * and task_layer5. Hangs on a null task.
 */
void task_alternate_layer_callback(void *value) {
    if (value == 0) {
        for (;;) {
        }
    }
    task_layer5_task = value;
    task_layer8 = value;
    task_layer5 = value;
}
