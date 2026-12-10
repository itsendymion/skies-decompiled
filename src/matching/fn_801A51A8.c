typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801A51A8Payload24 {
    u8 field_00;
} Fn801A51A8Payload24;

typedef struct Fn801A51A8Payload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    unsigned char pad_14[0x08];
    f32 field_1c;
    f32 field_20;
    unsigned char pad_24[0x10];
    f32 field_34;
    unsigned char pad_38[0x08];
    u8 field_40;
    unsigned char pad_41[0x0B];
    void *field_4c;
} Fn801A51A8Payload28;

typedef struct Fn801A51A8Object {
    unsigned char pad_00[0x24];
    Fn801A51A8Payload24 *payload_24;
    Fn801A51A8Payload28 *payload_28;
} Fn801A51A8Object;

extern const f32 lbl_8034B6B4;
extern const f32 lbl_8034B6EC;
extern const f32 lbl_8034B700;
extern const f32 lbl_8034B704;
extern const f32 lbl_8034B708;

extern void save_display_text_window_task(Fn801A51A8Object *object);
extern Fn801A51A8Object *task_create_after_parent(
    void *owner,
    void (*callback)(Fn801A51A8Object *)
);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);

Fn801A51A8Object *save_display_create_sibling_task(void *owner) {
    Fn801A51A8Object *object = task_create_after_parent(owner, save_display_text_window_task);

    object->payload_24 = arena_allocate_counted_flagged_list0(1, 0x58);
    object->payload_28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    object->payload_24->field_00 = 0;
    object->payload_28->field_40 = 0;
    object->payload_28->field_00 = lbl_8034B700;
    object->payload_28->field_04 = lbl_8034B704;
    object->payload_28->field_0c = lbl_8034B704;
    object->payload_28->field_08 = lbl_8034B708;
    object->payload_28->field_10 = lbl_8034B708;
    object->payload_28->field_1c = lbl_8034B6EC;
    object->payload_28->field_20 = lbl_8034B6EC;
    object->payload_28->field_34 = lbl_8034B6B4;
    object->payload_28->field_4c = 0;

    return object;
}
