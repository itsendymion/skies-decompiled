extern void *task_layer5;
extern void *task_layer5_task;

/*
 * Layer-5 root task callback (entry 5 of task_root_callbacks):
 * publishes the running root task in task_layer5 and task_layer5_task each pass.
 * Hangs on a null task.
 */
void task_root_layer5(void *value) {
    if (value == 0) {
        for (;;) {
        }
    }
    task_layer5 = value;
    task_layer5_task = value;
}
