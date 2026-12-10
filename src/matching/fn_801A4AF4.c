typedef struct Fn801A4AF4Object {
    char pad_00[0x24];
    void *field_24;
} Fn801A4AF4Object;

extern void save_display_backdrop_task(Fn801A4AF4Object *object);
extern Fn801A4AF4Object *task_create_at_head(
    void *parent,
    void (*callback)(Fn801A4AF4Object *)
);
extern void *arena_allocate_counted_flagged_list0(int count, int size);

Fn801A4AF4Object *save_display_backdrop_create(void *parent) {
    Fn801A4AF4Object *object = task_create_at_head(parent, save_display_backdrop_task);

    object->field_24 = arena_allocate_counted_flagged_list0(1, 6);
    return object;
}
