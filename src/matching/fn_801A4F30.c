typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801A4F30Object Fn801A4F30Object;

typedef struct Fn801A4F30Value24 {
    u8 field_00;
} Fn801A4F30Value24;

typedef struct Fn801A4F30Value28 {
    f32 value_00;
    f32 value_04;
    f32 value_08;
    f32 value_0C;
    f32 value_10;
    u8 pad_14[0x08];
    f32 value_1C;
    f32 value_20;
    u8 pad_24[0x10];
    f32 value_34;
    u8 pad_38[0x08];
    u8 field_40;
    u8 pad_41[0x13];
    u16 field_54;
} Fn801A4F30Value28;

typedef struct Fn801A4F30Object {
    u8 pad_00[0x24];
    Fn801A4F30Value24 *value_24;
    Fn801A4F30Value28 *value_28;
} Fn801A4F30Object;

extern void save_display_frame_task(Fn801A4F30Object *object);
extern Fn801A4F30Object *task_create_after_parent(
    void *owner,
    void (*callback)(Fn801A4F30Object *)
);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);

extern const f32 lbl_8034B6B4;
extern const f32 lbl_8034B6E0;
extern const f32 lbl_8034B6E4;
extern const f32 lbl_8034B6E8;
extern const f32 lbl_8034B6EC;

Fn801A4F30Object *save_display_create_task(void *owner) {
    Fn801A4F30Object *object = task_create_after_parent(owner, save_display_frame_task);

    object->value_24 = arena_allocate_counted_flagged_list0(1, 0x58);
    object->value_28 = arena_allocate_counted_flagged_list0(1, 0x6C);
    object->value_28->field_54 = 0;
    object->value_24->field_00 = 0;
    object->value_28->field_40 = 0;
    object->value_28->value_00 = lbl_8034B6E0;
    object->value_28->value_04 = lbl_8034B6E4;
    object->value_28->value_0C = lbl_8034B6E4;
    object->value_28->value_08 = lbl_8034B6E8;
    object->value_28->value_10 = lbl_8034B6E8;
    object->value_28->value_1C = lbl_8034B6B4;
    object->value_28->value_20 = lbl_8034B6EC;
    object->value_28->value_34 = lbl_8034B6B4;

    return object;
}
