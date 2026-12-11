typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ActorSyncCollisionListVec3 {
    float x;
    float y;
    float z;
} ActorSyncCollisionListVec3;

typedef struct ActorSyncCollisionListChild {
    u8 pad_00[0x18];
    ActorSyncCollisionListVec3 *position_18;
    u8 pad_1C[4];
    u32 *values_20;
} ActorSyncCollisionListChild;

typedef struct ActorSyncCollisionListOwner {
    u8 pad_00[0x38];
    ActorSyncCollisionListVec3 position_38;
    u32 value_44;
    u32 value_48;
    u32 value_4C;
    u8 pad_50[0x16C];
    ActorSyncCollisionListChild *child_1BC;
} ActorSyncCollisionListOwner;

extern void collision_list_update_world(ActorSyncCollisionListChild *child);

void actor_sync_collision_list(ActorSyncCollisionListOwner *owner)
{
    ActorSyncCollisionListChild *child;
    ActorSyncCollisionListVec3 *position;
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
