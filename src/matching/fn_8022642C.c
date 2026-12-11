typedef signed int s32;
typedef unsigned char u8;

typedef struct TaskRunSchedulerPassTask {
    void *callback_00;
    struct TaskRunSchedulerPassTask *next_04;
    struct TaskRunSchedulerPassTask *parent_08;
    void *field_0c;
    void *field_10;
    s32 index_14;
    u8 flags_18;
    u8 pad_19[0x02];
    u8 child_count_1b;
    u8 pad_1c[0x04];
    float value_20;
    struct TaskRunSchedulerPassTask *children_24[6];
} TaskRunSchedulerPassTask;

extern char task_scheduler_root[];
extern TaskRunSchedulerPassTask *task_deferred_queue[];
extern s32 task_deferred_count;
extern s32 task_index_limit;
extern float lbl_8034C5B8;

extern void arena_free_list0_clone(TaskRunSchedulerPassTask *task);
extern void task_run_deferred_queue(void);

typedef void (*Fn8022642CCallback)(TaskRunSchedulerPassTask *);

/*
 * One scheduler pass. task_scheduler_root: word 0 = anchor (previous visited task),
 * word 4 = current task, +8 = sentinel. Live tasks within the index limit
 * run now, or are queued by priority if negative; killed tasks are unlinked
 * and freed.
 */
void task_run_scheduler_pass(void) {
    TaskRunSchedulerPassTask *head = (TaskRunSchedulerPassTask *)task_scheduler_root;
    TaskRunSchedulerPassTask *cursor = (TaskRunSchedulerPassTask *)(task_scheduler_root + 8);

    task_deferred_count = 0;
    head->callback_00 = cursor;

    while ((cursor = cursor->next_04) != 0) {
        TaskRunSchedulerPassTask *parent = cursor->parent_08;

        /* Flag 0x20 is inherited from the parent. */
        if (parent != 0 && (parent->flags_18 & 0x20)) {
            cursor->flags_18 |= 0x20;
        }

        /* 0x40 = kill request. */
        if (!(cursor->flags_18 & 0x40)) {
            head->next_04 = cursor;
            /* Tasks above the task_set_index_limit index limit are kept but not run. */
            if (cursor->index_14 <= task_index_limit) {
                /*
                 * Priority below 0.0f: queue in task_deferred_queue (1024 slots, unchecked) until
                 * task_run_deferred_queue flushes it; after the flush (count -1) such tasks run inline.
                 */
                if (cursor->value_20 < lbl_8034C5B8 && task_deferred_count >= 0) {
                    s32 insert = 0;

                    while (insert < task_deferred_count &&
                           cursor->value_20 >= task_deferred_queue[insert]->value_20) {
                        insert++;
                    }

                    {
                        s32 i;

                        for (i = task_deferred_count; i > insert; i--) {
                            task_deferred_queue[i] = task_deferred_queue[i - 1];
                        }
                    }

                    task_deferred_queue[insert] = cursor;
                    task_deferred_count++;
                } else {
                    cursor->flags_18 |= 0x08;
                    ((Fn8022642CCallback)cursor->callback_00)(cursor);
                }
            }
            *(TaskRunSchedulerPassTask **)task_scheduler_root = cursor;
        } else if (cursor->flags_18 & 0x10) {
            /*
             * 0x10 postpones the kill by one pass. The anchor is not advanced here, so
             * if the next task is killed its unlink also drops this one (retail leak).
             */
            cursor->flags_18 = cursor->flags_18 & ~0x10;
        } else {
            /* Tasks without extra payload own up to six allocations at +0x24. */
            if (cursor->field_10 == 0) {
                TaskRunSchedulerPassTask **child = cursor->children_24;
                s32 count = 6;

                do {
                    TaskRunSchedulerPassTask *task = *child;

                    if (task != 0) {
                        arena_free_list0_clone(task);
                    }
                    count--;
                    child++;
                } while (count > 0);
            }

            {
                TaskRunSchedulerPassTask *saved_head = (TaskRunSchedulerPassTask *)task_scheduler_root;
                TaskRunSchedulerPassTask *prev = saved_head->callback_00;

                prev->next_04 = cursor->next_04;
                arena_free_list0_clone(cursor);
                cursor = ((TaskRunSchedulerPassTask *)task_scheduler_root)->callback_00;
            }
        }
    }

    /* Flush the queue if no layer-6 root (task_root_layer6_flush_deferred) flushed it. */
    if (task_deferred_count > 0) {
        task_run_deferred_queue();
    }
}
