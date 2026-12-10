extern int task_index_limit;

/*
 * Sets the scheduler index limit: task_run_scheduler_pass runs only tasks whose root
 * index is <= this value (0x7FFFFFFF runs all).
 */
void task_set_index_limit(int arg0) {
    task_index_limit = arg0;
}
