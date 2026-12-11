typedef unsigned int u32;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct CollisionListNewCapsuleVec3f {
    f32 x;
    f32 y;
    f32 z;
} CollisionListNewCapsuleVec3f;

typedef struct CollisionListNewCapsuleVec3u {
    u32 x;
    u32 y;
    u32 z;
} CollisionListNewCapsuleVec3u;

typedef struct CollisionListNewCapsulePair {
    void *first;
    void *second;
} CollisionListNewCapsulePair;

typedef struct CollisionListNewCapsuleInput {
    CollisionListNewCapsulePair field_00;
    void *field_08;
    CollisionListNewCapsulePair field_0c;
    void *field_14;
    f32 field_18;
} CollisionListNewCapsuleInput;

typedef struct CollisionListNewCapsuleObject {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    s16 field_0c;
    u16 field_0e;
    u32 field_10;
    u32 field_14;
    CollisionListNewCapsuleVec3f *field_18;
    CollisionListNewCapsuleVec3f *field_1c;
    CollisionListNewCapsuleVec3u *field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    CollisionListNewCapsulePair field_38;
    void *field_40;
    CollisionListNewCapsulePair field_44;
    void *field_4c;
    f32 field_50;
    u32 field_54;
    u32 field_58;
    u32 field_5c;
    u32 field_60;
    u32 field_64;
    u32 field_68;
    u32 field_6c;
    CollisionListNewCapsuleVec3f vector_70;
    CollisionListNewCapsuleVec3f vector_7c;
    CollisionListNewCapsuleVec3u vector_88;
} CollisionListNewCapsuleObject;

extern const f32 lbl_8034C594;
extern const f32 lbl_8034C5A4;
extern CollisionListNewCapsuleObject *arena_allocate_counted_flagged_list0(s32 count, s32 size);

CollisionListNewCapsuleObject *collision_list_new_capsule(CollisionListNewCapsuleInput *input) {
    CollisionListNewCapsuleObject *object = arena_allocate_counted_flagged_list0(1, 0x94);

    if (object != 0) {
        object->field_18 = &object->vector_70;
        object->field_1c = object->field_18 + 1;
        object->field_20 = (CollisionListNewCapsuleVec3u *)(object->field_1c + 1);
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
        object->field_38 = input->field_00;
        object->field_40 = input->field_08;
        object->field_44 = input->field_0c;
        object->field_4c = input->field_14;
        object->field_50 = input->field_18;
        object->field_34 = 2;
    }

    return object;
}
