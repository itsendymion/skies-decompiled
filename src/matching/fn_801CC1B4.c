typedef unsigned long size_t;

typedef struct FileRequestQueueReadOwner {
    char *path_00;
    void *field_04;
} FileRequestQueueReadOwner;

typedef struct FileRequestQueueReadNode {
    void *field_00;
    void *field_04;
    void *field_08;
    void *field_0C;
    void *field_10;
    void *field_14;
    void *field_18;
    void *field_1C;
    void *field_20;
    FileRequestQueueReadOwner *owner_24;
    void *field_28;
    void *field_2C;
    struct FileRequestQueueReadNode *next_30;
} FileRequestQueueReadNode;

extern const char file_request_queue_read_message1[];
extern const char file_request_queue_read_message2[];
extern FileRequestQueueReadNode *file_request_queue;

extern size_t strlen(const char *str);
extern void *arena_allocate_list2(unsigned long size);
extern void debug_print_compiled_out(const char *format, ...);
extern char *fn_8025F120(char *dst, const char *src);

/*
 * Queues an automatic file read ("Fio Auto"): allocates an owner that
 * holds a copy of the path, appends a 0x34-byte request node to the queue
 * file_request_queue, and returns the owner. Allocation failures are not handled.
 */
#pragma optimize_for_size on
FileRequestQueueReadOwner *file_request_queue_read(const char *path) {
    FileRequestQueueReadOwner *owner;
    FileRequestQueueReadNode *node;
    FileRequestQueueReadNode *cursor;
    FileRequestQueueReadNode *next;

    /* 8-byte owner header, then the path and its terminator. */
    owner = arena_allocate_list2(strlen(path) + 9);
    if (owner == 0) {
        debug_print_compiled_out(file_request_queue_read_message2, path);
    }

    owner->path_00 = (char *)(owner + 1);
    fn_8025F120(owner->path_00, path);
    owner->field_04 = 0;

    node = arena_allocate_list2(0x34);
    if (node == 0) {
        debug_print_compiled_out(file_request_queue_read_message1);
    }

    node->field_00 = 0;
    node->field_04 = 0;
    node->field_08 = 0;
    node->field_18 = 0;
    node->field_0C = 0;
    node->field_10 = 0;
    node->field_1C = 0;
    node->field_14 = 0;
    node->field_20 = 0;
    node->owner_24 = owner;
    node->field_28 = 0;
    node->field_2C = 0;
    node->next_30 = 0;

    /* Append at the tail: the head slot is treated as a node's next field. */
    cursor = (FileRequestQueueReadNode *)&file_request_queue;
    for (;;) {
        next = *(FileRequestQueueReadNode **)cursor;
        if (next == 0) {
            break;
        }
        cursor = (FileRequestQueueReadNode *)&next->next_30;
    }
    *(FileRequestQueueReadNode **)cursor = node;

    return owner;
}
#pragma optimize_for_size reset
