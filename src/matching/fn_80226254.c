extern void *task_layer7;

/*
 * Layer-7 root task callback (entry 7 of task_root_callbacks):
 * publishes the running root task in task_layer7 each pass.
 * Hangs on a null task.
 */
void task_root_layer7(void *value) {
    if (value == 0) {
        for (;;) {
        }
    }
    task_layer7 = value;
}
