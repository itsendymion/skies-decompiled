extern void *task_layer8;

/*
 * Layer-8 root task callback (entry 8 of task_root_callbacks):
 * publishes the running root task in task_layer8 each pass.
 * Hangs on a null task.
 */
void task_root_layer8(void *value) {
    if (value == 0) {
        for (;;) {
        }
    }
    task_layer8 = value;
}
