extern void *task_layer3;

/*
 * Layer-3 root task callback (entry 3 of task_root_callbacks):
 * publishes the running root task in task_layer3 each pass.
 * Hangs on a null task.
 */
void task_root_layer3(void *value) {
    if (value == 0) {
        for (;;) {
        }
    }
    task_layer3 = value;
}
