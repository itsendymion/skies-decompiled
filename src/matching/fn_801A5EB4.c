typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801A5EB4Payload24 {
    u8 field_00;
} Fn801A5EB4Payload24;

typedef struct Fn801A5EB4Payload28 {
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
    u8 pad_50[0x04];
    u16 field_54;
} Fn801A5EB4Payload28;

typedef struct Fn801A5EB4Object {
    u8 pad_00[0x24];
    Fn801A5EB4Payload24 *payload_24;
    Fn801A5EB4Payload28 *payload_28;
} Fn801A5EB4Object;

extern const f32 lbl_8034B6B4;
extern const f32 lbl_8034B77C;
extern const f32 lbl_8034B780;
extern const f32 lbl_8034B784;
extern const f32 lbl_8034B788;
extern const f32 lbl_8034B78C;
__declspec(section ".sdata") extern const char lbl_803467F8[];
__declspec(section ".sdata") extern const char lbl_80346800[];

extern void save_display_draw_choice_box(Fn801A5EB4Object *object);
extern Fn801A5EB4Object *task_create_after_parent(
    void *owner,
    void (*callback)(Fn801A5EB4Object *)
);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void panel_record_reset_to_lower(Fn801A5EB4Payload28 *payload);

Fn801A5EB4Object *save_display_create_choice_box_task(void *owner, u16 selector) {
    Fn801A5EB4Object *object = task_create_after_parent(owner, save_display_draw_choice_box);

    object->payload_24 = arena_allocate_counted_flagged_list0(1, 0x58);
    object->payload_28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    object->payload_24->field_00 = 0;
    object->payload_28->field_40 = 0;
    object->payload_28->field_54 = selector;

    if (selector == 0) {
        object->payload_28->field_00 = lbl_8034B77C;
        object->payload_28->field_04 = lbl_8034B780;
        object->payload_28->field_0c = lbl_8034B780;
        object->payload_28->field_08 = lbl_8034B784;
        object->payload_28->field_10 = lbl_8034B784;
        object->payload_28->field_4c = lbl_803467F8;
    } else {
        object->payload_28->field_00 = lbl_8034B788;
        object->payload_28->field_04 = lbl_8034B780;
        object->payload_28->field_0c = lbl_8034B780;
        object->payload_28->field_08 = lbl_8034B78C;
        object->payload_28->field_10 = lbl_8034B78C;
        object->payload_28->field_4c = lbl_80346800;
    }

    object->payload_28->field_34 = lbl_8034B6B4;
    panel_record_reset_to_lower(object->payload_28);
    return object;
}
