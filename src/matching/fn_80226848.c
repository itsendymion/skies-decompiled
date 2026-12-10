typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn80226848Task {
    void *callback_00;
    struct Fn80226848Task *next_04;
    struct Fn80226848Task *parent_08;
    void *field_0c;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 pad_19[0x02];
    u8 child_count_1b;
    u8 pad_1c[0x04];
    float value_20;
} Fn80226848Task;

extern char task_scheduler_root[];
extern float lbl_8034C5B8;

extern Fn80226848Task *arena_allocate_counted_flagged_list0(s32 count, s32 size);

/*
 * Creates a child task with `size` extra payload bytes, linked after the
 * current task (task_scheduler_root word 4) rather than after parent, and makes it
 * current so successive creations keep their order.
 */
Fn80226848Task *task_create_payload_after_current(Fn80226848Task *parent, void *callback, s32 size) {
    Fn80226848Task *task = arena_allocate_counted_flagged_list0(1, size + 0x40);

    if (task != 0) {
        float value = lbl_8034C5B8;
        Fn80226848Task *head = (Fn80226848Task *)task_scheduler_root;
        u8 zero = 0;

        task->value_20 = value;
        {
            Fn80226848Task *tail = head->next_04;
            task->next_04 = tail->next_04;
            tail->next_04 = task;
            head->next_04 = task;
        }
        task->callback_00 = callback;
        task->parent_08 = parent;
        task->size_10 = size;
        task->index_14 = parent->index_14;
        task->flags_18 = zero;
        task->child_count_1b = parent->child_count_1b + 1;
    }

    return task;
}
