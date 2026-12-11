typedef struct SaveDisplayBackdropCreateObject {
    char pad_00[0x24];
    void *field_24;
} SaveDisplayBackdropCreateObject;

extern void save_display_backdrop_task(SaveDisplayBackdropCreateObject *object);
extern SaveDisplayBackdropCreateObject *task_create_at_head(
    void *parent,
    void (*callback)(SaveDisplayBackdropCreateObject *)
);
extern void *arena_allocate_counted_flagged_list0(int count, int size);

SaveDisplayBackdropCreateObject *save_display_backdrop_create(void *parent) {
    SaveDisplayBackdropCreateObject *object = task_create_at_head(parent, save_display_backdrop_task);

    object->field_24 = arena_allocate_counted_flagged_list0(1, 6);
    return object;
}
