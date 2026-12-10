typedef struct Node {
    void *value;
    struct Node *next;
} Node;

extern char task_scheduler_root[];

/*
 * Returns target if it is still linked in the scheduler task list (walked
 * from the sentinel at task_scheduler_root+8), else null.
 */
void *task_is_linked(void *target) {
    Node *node = (Node *)(task_scheduler_root + 8);

    /* Side effect: resets the scheduler anchor (word 0) to the sentinel. */
    *(Node **)task_scheduler_root = node;
    while ((node = node->next) != 0) {
        if (node == target) {
            return node;
        }
    }

    return 0;
}
