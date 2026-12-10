extern void* window_task_layer;
extern void* task_layer3;
extern void* task_layer2;
extern void* task_layer4;

/*
 * Root callback, entry 2 of the alternate table task_root_callbacks_alternate: publishes the
 * task as task_layer4 and the layer 2-4 parents. Hangs on a null task.
 */
void task_alternate_root_layers_2_to_4(void* value) {
    if (value == 0) {
        for (;;) {
        }
    }

    task_layer4 = value;
    window_task_layer = value;
    task_layer3 = value;
    task_layer2 = value;
}
