extern void *task_layer6;

void task_run_deferred_queue(void);

/*
 * Layer-6 root task callback (entry 6 of task_root_callbacks): publishes the
 * running root task in task_layer6 and flushes the deferred priority queue
 * (task_run_deferred_queue) at this point of each pass. Hangs on a null task.
 */
void task_root_layer6_flush_deferred(void *value) {
    if (value == 0) {
        for (;;) {
        }
    }
    task_layer6 = value;
    task_run_deferred_queue();
}
