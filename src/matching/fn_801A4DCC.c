typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SaveDisplayFadeCreateObject {
    u8 pad_00[0x19];
    u8 field_19;
    u8 pad_1A[0x0A];
    float *value_24;
} SaveDisplayFadeCreateObject;

extern const float lbl_8034B6D8;
extern void save_display_fade_task(void);
extern SaveDisplayFadeCreateObject *task_create_after_parent(void *owner, void (*callback)(void));
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);

SaveDisplayFadeCreateObject *save_display_fade_create(void *owner, u32 mode)
{
    SaveDisplayFadeCreateObject *object = task_create_after_parent(owner, save_display_fade_task);

    object->value_24 = arena_allocate_counted_flagged_list0(1, 4);
    if ((u16)mode == 0) {
        *object->value_24 = lbl_8034B6D8;
        object->field_19 = 0;
    } else {
        *object->value_24 = lbl_8034B6D8;
        object->field_19 = 1;
    }

    return object;
}
