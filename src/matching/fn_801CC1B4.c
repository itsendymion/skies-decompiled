typedef unsigned long size_t;

typedef struct Fn801CC1B4Owner {
    char *path_00;
    void *field_04;
} Fn801CC1B4Owner;

typedef struct Fn801CC1B4Node {
    void *field_00;
    void *field_04;
    void *field_08;
    void *field_0C;
    void *field_10;
    void *field_14;
    void *field_18;
    void *field_1C;
    void *field_20;
    Fn801CC1B4Owner *owner_24;
    void *field_28;
    void *field_2C;
    struct Fn801CC1B4Node *next_30;
} Fn801CC1B4Node;

extern const char lbl_802C4180[];
extern const char lbl_802C41A8[];
extern Fn801CC1B4Node *file_request_queue;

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
Fn801CC1B4Owner *file_request_queue_read(const char *path) {
    Fn801CC1B4Owner *owner;
    Fn801CC1B4Node *node;
    Fn801CC1B4Node *cursor;
    Fn801CC1B4Node *next;

    /* 8-byte owner header, then the path and its terminator. */
    owner = arena_allocate_list2(strlen(path) + 9);
    if (owner == 0) {
        debug_print_compiled_out(lbl_802C41A8, path);
    }

    owner->path_00 = (char *)(owner + 1);
    fn_8025F120(owner->path_00, path);
    owner->field_04 = 0;

    node = arena_allocate_list2(0x34);
    if (node == 0) {
        debug_print_compiled_out(lbl_802C4180);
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
    cursor = (Fn801CC1B4Node *)&file_request_queue;
    for (;;) {
        next = *(Fn801CC1B4Node **)cursor;
        if (next == 0) {
            break;
        }
        cursor = (Fn801CC1B4Node *)&next->next_30;
    }
    *(Fn801CC1B4Node **)cursor = node;

    return owner;
}
#pragma optimize_for_size reset
