extern void *task_layer2;

/*
 * Layer-2 root task callback (entry 2 of task_root_callbacks):
 * publishes the running root task in task_layer2 each pass.
 * Hangs on a null task.
 */
void task_root_layer2(void *value) {
    if (value == 0) {
        for (;;) {
        }
    }
    task_layer2 = value;
}
