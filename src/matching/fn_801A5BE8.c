typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SaveDisplayCreateTitledBoxTaskPayload24 {
    u8 field_00;
} SaveDisplayCreateTitledBoxTaskPayload24;

typedef struct SaveDisplayCreateTitledBoxTaskPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u8 pad_14[0x20];
    f32 field_34;
    u8 pad_38[0x08];
    u8 field_40;
    u8 pad_41[0x0B];
    const char *field_4c;
    u8 pad_50[0x18];
} SaveDisplayCreateTitledBoxTaskPayload28;

typedef struct SaveDisplayCreateTitledBoxTaskObject {
    u8 pad_00[0x24];
    SaveDisplayCreateTitledBoxTaskPayload24 *payload_24;
    SaveDisplayCreateTitledBoxTaskPayload28 *payload_28;
} SaveDisplayCreateTitledBoxTaskObject;

extern const f32 lbl_8034B6B4;
extern const f32 lbl_8034B764;
extern const f32 lbl_8034B768;
extern const f32 lbl_8034B76C;
extern const f32 lbl_8034B770;
extern const f32 lbl_8034B774;
__declspec(section ".sdata") extern const char save_title_text_upper[];
__declspec(section ".sdata") extern const char save_title_text_lower[];

extern void save_display_draw_titled_box(SaveDisplayCreateTitledBoxTaskObject *object);
extern SaveDisplayCreateTitledBoxTaskObject *task_create_after_parent(
    void *owner,
    void (*callback)(SaveDisplayCreateTitledBoxTaskObject *)
);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void panel_record_reset_to_lower(SaveDisplayCreateTitledBoxTaskPayload28 *payload);

SaveDisplayCreateTitledBoxTaskObject *save_display_create_titled_box_task(void *owner, u16 selector) {
    SaveDisplayCreateTitledBoxTaskObject *object = task_create_after_parent(owner, save_display_draw_titled_box);

    object->payload_24 = arena_allocate_counted_flagged_list0(1, 0x58);
    object->payload_28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    object->payload_24->field_00 = 0;
    object->payload_28->field_40 = 1;

    if (selector == 0) {
        object->payload_28->field_00 = lbl_8034B764;
        object->payload_28->field_04 = lbl_8034B768;
        object->payload_28->field_0c = lbl_8034B768;
        object->payload_28->field_08 = lbl_8034B76C;
        object->payload_28->field_10 = lbl_8034B76C;
        object->payload_28->field_4c = save_title_text_upper;
    } else {
        object->payload_28->field_00 = lbl_8034B770;
        object->payload_28->field_04 = lbl_8034B768;
        object->payload_28->field_0c = lbl_8034B768;
        object->payload_28->field_08 = lbl_8034B774;
        object->payload_28->field_10 = lbl_8034B774;
        object->payload_28->field_4c = save_title_text_lower;
    }

    object->payload_28->field_34 = lbl_8034B6B4;
    panel_record_reset_to_lower(object->payload_28);
    return object;
}
