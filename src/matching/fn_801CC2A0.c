typedef unsigned long size_t;

typedef struct FileRequestQueueReadWithCallbackOwner {
    char *path_00;
    void *field_04;
} FileRequestQueueReadWithCallbackOwner;

typedef struct FileRequestQueueReadWithCallbackNode {
    void *field_00;
    void *field_04;
    void *field_08;
    void *field_0C;
    void *field_10;
    void *field_14;
    void *field_18;
    void *field_1C;
    void *field_20;
    FileRequestQueueReadWithCallbackOwner *owner_24;
    void *field_28;
    void *field_2C;
    struct FileRequestQueueReadWithCallbackNode *next_30;
} FileRequestQueueReadWithCallbackNode;

extern const char file_request_queue_read_message1[];
extern const char file_request_queue_read_message2[];
extern FileRequestQueueReadWithCallbackNode *file_request_queue;

extern size_t strlen(const char *str);
extern void *arena_allocate_list2(unsigned long size);
extern void debug_print_compiled_out(const char *format, ...);
extern char *fn_8025F120(char *dst, const char *src);

/*
 * Same as file_request_queue_read, but the request node also carries a completion
 * callback (+0x28) and its context (+0x2C), which file_request_pump_queue calls with
 * the loaded buffer.
 */
FileRequestQueueReadWithCallbackOwner *file_request_queue_read_with_callback(const char *path, void *field_28, void *field_2C) {
    FileRequestQueueReadWithCallbackOwner *owner;
    FileRequestQueueReadWithCallbackNode *node;
    FileRequestQueueReadWithCallbackNode *cursor;
    FileRequestQueueReadWithCallbackNode *next;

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
    node->field_28 = field_28;
    node->field_2C = field_2C;
    node->next_30 = 0;

    cursor = (FileRequestQueueReadWithCallbackNode *)&file_request_queue;
    for (;;) {
        next = *(FileRequestQueueReadWithCallbackNode **)cursor;
        if (next == 0) {
            break;
        }
        cursor = (FileRequestQueueReadWithCallbackNode *)&next->next_30;
    }
    *(FileRequestQueueReadWithCallbackNode **)cursor = node;

    return owner;
}
