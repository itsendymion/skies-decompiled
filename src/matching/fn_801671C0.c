typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn801671C0Vec3 {
    float x;
    float y;
    float z;
} Fn801671C0Vec3;

typedef struct Fn801671C0Child {
    u8 pad_00[0x18];
    Fn801671C0Vec3 *position_18;
    u8 pad_1C[4];
    u32 *values_20;
} Fn801671C0Child;

typedef struct Fn801671C0Owner {
    u8 pad_00[0x38];
    Fn801671C0Vec3 position_38;
    u32 value_44;
    u32 value_48;
    u32 value_4C;
    u8 pad_50[0x16C];
    Fn801671C0Child *child_1BC;
} Fn801671C0Owner;

extern void collision_list_update_world(Fn801671C0Child *child);

void actor_sync_collision_list(Fn801671C0Owner *owner)
{
    Fn801671C0Child *child;
    Fn801671C0Vec3 *position;
    float x;
    float y;
    float z;

    if (owner == 0) {
        return;
    }
    if (owner->child_1BC == 0) {
        return;
    }

    child = owner->child_1BC;
    position = child->position_18;
    x = owner->position_38.x;
    y = owner->position_38.y;
    z = owner->position_38.z;
    position->z = z;
    position->y = y;
    position->x = x;

    owner->child_1BC->values_20[0] = owner->value_44;
    owner->child_1BC->values_20[1] = owner->value_48;
    owner->child_1BC->values_20[2] = owner->value_4C;
    collision_list_update_world(owner->child_1BC);
}
