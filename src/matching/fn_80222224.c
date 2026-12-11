typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct CollisionListNewBoxVec3f {
    f32 x;
    f32 y;
    f32 z;
} CollisionListNewBoxVec3f;

typedef struct CollisionListNewBoxVec3s32 {
    s32 x;
    s32 y;
    s32 z;
} CollisionListNewBoxVec3s32;

typedef struct CollisionListNewBoxRecord {
    u32 first;
    u32 second;
    u32 third;
} CollisionListNewBoxRecord;

typedef struct CollisionListNewBoxDescriptor {
    CollisionListNewBoxRecord records[8];
} CollisionListNewBoxDescriptor;

typedef struct CollisionListNewBoxInput {
    CollisionListNewBoxDescriptor descriptor;
} CollisionListNewBoxInput;

typedef struct CollisionListNewBoxObject {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    s16 field_0c;
    u16 field_0e;
    u32 field_10;
    u32 field_14;
    CollisionListNewBoxVec3f *field_18;
    CollisionListNewBoxVec3f *field_1c;
    CollisionListNewBoxVec3s32 *field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    CollisionListNewBoxDescriptor descriptor;
    u8 pad_98[0x60];
    CollisionListNewBoxVec3f vector_f8;
    CollisionListNewBoxVec3f vector_104;
    CollisionListNewBoxVec3s32 vector_110;
} CollisionListNewBoxObject;

extern const f32 lbl_8034C594;
extern const f32 lbl_8034C5A4;
extern CollisionListNewBoxObject *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void *memset(void *destination, s32 value, u32 size);
extern void box_corners_sort(u32 *descriptor);

CollisionListNewBoxObject *collision_list_new_box(CollisionListNewBoxInput *input)
{
    CollisionListNewBoxObject *object = arena_allocate_counted_flagged_list0(1, 0x11c);

    if (object != 0) {
        memset(object, 0, 0x11c);
        object->field_18 = &object->vector_f8;
        object->field_1c = object->field_18 + 1;
        object->field_20 = (CollisionListNewBoxVec3s32 *)(object->field_1c + 1);
        object->field_24 = 0;
        object->field_28 = 0;
        object->field_18->z = lbl_8034C594;
        object->field_18->y = lbl_8034C594;
        object->field_18->x = lbl_8034C594;
        object->field_20->z = 0;
        object->field_20->y = 0;
        object->field_20->x = 0;
        object->field_1c->z = lbl_8034C5A4;
        object->field_1c->y = lbl_8034C5A4;
        object->field_1c->x = lbl_8034C5A4;
        object->field_0c = 1;
        object->field_0e = 0xFFFF;
        object->field_00 = 0;
        object->field_30 = 0;
        object->field_2c = 0;
        object->descriptor.records[0] = input->descriptor.records[0];
        object->descriptor.records[1] = input->descriptor.records[1];
        object->descriptor.records[2] = input->descriptor.records[2];
        object->descriptor.records[3] = input->descriptor.records[3];
        object->descriptor.records[4] = input->descriptor.records[4];
        object->descriptor.records[5] = input->descriptor.records[5];
        object->descriptor.records[6] = input->descriptor.records[6];
        object->descriptor.records[7] = input->descriptor.records[7];
        box_corners_sort((u32 *)&object->descriptor);
        object->field_34 = 0;
    }

    return object;
}
