extern void *task_layer0;

/*
 * Layer-0 root task callback (entry 0 of task_root_callbacks):
 * publishes the running root task in task_layer0 each pass (also entry 0 of task_root_callbacks_alternate).
 * Hangs on a null task.
 */
void task_root_layer0(void *value) {
    if (value == 0) {
        for (;;) {
        }
    }
    task_layer0 = value;
}
