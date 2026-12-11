typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ActorStepAnglesPublishVec3 {
    float x;
    float y;
    float z;
} ActorStepAnglesPublishVec3;

typedef struct ActorStepAnglesPublishChild {
    u8 pad_00[0x18];
    ActorStepAnglesPublishVec3 *position_18;
    u8 pad_1C[4];
    u32 *values_20;
} ActorStepAnglesPublishChild;

typedef struct ActorStepAnglesPublishOwner {
    u8 pad_00[0x38];
    ActorStepAnglesPublishVec3 position_38;
    u32 value_44;
    u32 value_48;
    u32 value_4C;
    u8 pad_50[0x16C];
    ActorStepAnglesPublishChild *child_1BC;
} ActorStepAnglesPublishOwner;

extern void collision_list_update_world(ActorStepAnglesPublishChild *child);

static inline void publish_transform(ActorStepAnglesPublishOwner *owner)
{
    ActorStepAnglesPublishChild *child;
    ActorStepAnglesPublishVec3 *position;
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

static inline int update_axis(u8 *state, unsigned int axis) {
    if (state != 0 && axis < 3) {
        short remaining;
        *(int *)(state + 0x44 + axis * 4) += *(int *)(state + 0x68 + axis * 4);
        remaining = (short)(*(int *)(state + 0x110 + axis * 4) - *(int *)(state + 0x44 + axis * 4));
        if ((*(int *)(state + 0x68 + axis * 4) > 0 && remaining <= 0) ||
            (*(int *)(state + 0x68 + axis * 4) <= 0 && remaining >= 0)) {
            *(int *)(state + 0x44 + axis * 4) = *(int *)(state + 0x110 + axis * 4);
            return 1;
        }
    }
    return 0;
}
static inline int update_angles(u8 *state) {
    int complete = 1;
    unsigned int axis;
    if (state != 0) {
        for (axis = 0; axis < 3; axis++) complete = update_axis(state, axis) && complete;
    }
    return complete;
}
int actor_step_angles_publish(u8 *state, float value) {
    int complete = 1;
    if (state != 0) {
        complete = update_angles(state);
        publish_transform((ActorStepAnglesPublishOwner *)state);
        if (complete) *(float *)(state + 0x190) = value;
    }
    return complete;
}
