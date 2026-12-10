typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn802268E8Task {
    void *callback_00;
    struct Fn802268E8Task *next_04;
    struct Fn802268E8Task *parent_08;
    void *field_0c;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 pad_19[0x02];
    u8 child_count_1b;
    u8 pad_1c[0x04];
    float value_20;
} Fn802268E8Task;

extern char task_scheduler_root[];
extern float lbl_8034C5B8;

extern Fn802268E8Task *arena_allocate_counted_flagged_list0(s32 count, s32 size);

Fn802268E8Task *task_set_task(Fn802268E8Task *parent, void *callback) {
    Fn802268E8Task *task = arena_allocate_counted_flagged_list0(1, 0x40);

    if (task != 0) {
        float value = lbl_8034C5B8;
        Fn802268E8Task *head = (Fn802268E8Task *)task_scheduler_root;
        u8 zero = 0;

        task->value_20 = value;
        {
            Fn802268E8Task *tail = head->next_04;
            task->next_04 = tail->next_04;
            tail->next_04 = task;
            head->next_04 = task;
        }
        task->callback_00 = callback;
        task->parent_08 = parent;
        task->size_10 = zero;
        task->index_14 = parent->index_14;
        task->flags_18 = zero;
        task->child_count_1b = parent->child_count_1b + 1;
    }

    return task;
}
