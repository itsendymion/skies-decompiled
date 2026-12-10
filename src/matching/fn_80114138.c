typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#pragma fp_contract on

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct CollisionQuery {
    u8 reserved_00[0x24];
    u16 flags_24;
    u8 reserved_26[2];
    u32 field_28;
    s16 field_2C;
    s16 field_2E;
    u16 field_30;
} CollisionQuery;

typedef struct RouteObject {
    u8 reserved_00[0x38];
    Vec3 position_38;
    u8 reserved_44[0x88];
    Vec3 direction_CC;
    Vec3 direction_D8;
    u8 reserved_E4[0xD4];
    void *collision_1B8;
} RouteObject;

extern const f32 lbl_80349DE8;
extern const f32 lbl_80349DEC;

extern void rotation_scaled_fixed_vector(Vec3 *destination, const s32 rotation[2], s32 z,
                        f32 scale);
extern s32 ground_probe_linked(Vec3 *hit, const Vec3 *start, const Vec3 *end,
                       CollisionQuery *query);

s32 actor_push_out_walls(RouteObject *object, s32 angle, const s32 rotation[3])
{
    Vec3 base;
    Vec3 target;
    Vec3 hit;
    Vec3 offset;
    CollisionQuery query;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 count;

    rotation_scaled_fixed_vector(&offset, rotation, angle - 0x4000, lbl_80349DE8);

    dx = lbl_80349DE8 * object->direction_D8.x;
    dy = lbl_80349DE8 * object->direction_D8.y;
    dz = lbl_80349DE8 * object->direction_D8.z;
    base.x = object->position_38.x + dx;
    base.y = object->position_38.y + dy;
    base.z = object->position_38.z + dz;
    target.x = base.x + offset.x;
    target.y = base.y + offset.y;
    target.z = base.z + offset.z;
    count = 0;

    query.field_28 = *(u32 *)((u8 *)object->collision_1B8 + 0x28);
    query.field_2C = *(s16 *)((u8 *)object->collision_1B8 + 0x2C);
    query.field_2E = *(s16 *)((u8 *)object->collision_1B8 + 0x2E);
    query.field_30 = *(u16 *)((u8 *)object->collision_1B8 + 0x30);
    if (ground_probe_linked(&hit, &base, &target, &query) != 0 &&
        (query.flags_24 & 0x4800) == 0x4800) {
        count = 1;
        object->position_38.x += hit.x - target.x;
        object->position_38.y += hit.y - target.y;
        object->position_38.z += hit.z - target.z;
        base.x = object->position_38.x + dx;
        base.y = object->position_38.y + dy;
        base.z = object->position_38.z + dz;
    }

    target.x = base.x - offset.x;
    target.y = base.y - offset.y;
    target.z = base.z - offset.z;
    query.field_28 = *(u32 *)((u8 *)object->collision_1B8 + 0x28);
    query.field_2C = *(s16 *)((u8 *)object->collision_1B8 + 0x2C);
    query.field_2E = *(s16 *)((u8 *)object->collision_1B8 + 0x2E);
    query.field_30 = *(u16 *)((u8 *)object->collision_1B8 + 0x30);
    if (ground_probe_linked(&hit, &base, &target, &query) != 0 &&
        (query.flags_24 & 0x4800) == 0x4800) {
        count += 1;
        object->position_38.x += hit.x - target.x;
        object->position_38.y += hit.y - target.y;
        object->position_38.z += hit.z - target.z;
        base.x = object->position_38.x + dx;
        base.y = object->position_38.y + dy;
        base.z = object->position_38.z + dz;
    }

    target.x = base.x + lbl_80349DEC * object->direction_CC.x;
    target.y = base.y + lbl_80349DEC * object->direction_CC.y;
    target.z = base.z + lbl_80349DEC * object->direction_CC.z;
    query.field_28 = *(u32 *)((u8 *)object->collision_1B8 + 0x28);
    query.field_2C = *(s16 *)((u8 *)object->collision_1B8 + 0x2C);
    query.field_2E = *(s16 *)((u8 *)object->collision_1B8 + 0x2E);
    query.field_30 = *(u16 *)((u8 *)object->collision_1B8 + 0x30);
    if (ground_probe_linked(&hit, &base, &target, &query) != 0 &&
        (query.flags_24 & 0x4800) == 0x4800) {
        count += 1;
        object->position_38.x += hit.x - target.x;
        object->position_38.y += hit.y - target.y;
        object->position_38.z += hit.z - target.z;
    }

    return count != 0;
}
