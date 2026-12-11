typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct CollisionListNewSphereVec3f {
    f32 x;
    f32 y;
    f32 z;
} CollisionListNewSphereVec3f;

typedef struct CollisionListNewSphereVec3u {
    u32 x;
    u32 y;
    u32 z;
} CollisionListNewSphereVec3u;

typedef struct CollisionListNewSpherePair {
    u32 first;
    u32 second;
} CollisionListNewSpherePair;

typedef struct CollisionListNewSphereInput {
    CollisionListNewSpherePair field_00;
    u32 field_08;
    f32 field_0c;
} CollisionListNewSphereInput;

typedef struct CollisionListNewSphereObject {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    s16 field_0c;
    u16 field_0e;
    u32 field_10;
    u32 field_14;
    CollisionListNewSphereVec3f *field_18;
    CollisionListNewSphereVec3f *field_1c;
    CollisionListNewSphereVec3u *field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    CollisionListNewSpherePair field_38;
    u32 field_40;
    f32 field_44;
    u32 field_48;
    u32 field_4c;
    u32 field_50;
    u32 field_54;
    CollisionListNewSphereVec3f vector_58;
    CollisionListNewSphereVec3f vector_64;
    CollisionListNewSphereVec3u vector_70;
} CollisionListNewSphereObject;

extern const f32 lbl_8034C594;
extern const f32 lbl_8034C5A4;
extern CollisionListNewSphereObject *arena_allocate_counted_flagged_list0(s32 count, s32 size);

CollisionListNewSphereObject *collision_list_new_sphere(CollisionListNewSphereInput *input)
{
    CollisionListNewSphereObject *object = arena_allocate_counted_flagged_list0(1, 0x7c);

    if (object != 0) {
        object->field_18 = &object->vector_58;
        object->field_1c = object->field_18 + 1;
        object->field_20 = (CollisionListNewSphereVec3u *)(object->field_1c + 1);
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
        object->field_34 = 1;
    }

    return object;
}
