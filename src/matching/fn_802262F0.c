extern void *task_layer1;

/*
 * Layer-1 root task callback (entry 1 of task_root_callbacks):
 * publishes the running root task in task_layer1 each pass (also entry 1 of task_root_callbacks_alternate).
 * Hangs on a null task.
 */
void task_root_layer1(void *value) {
    if (value == 0) {
        for (;;) {
        }
    }
    task_layer1 = value;
}
