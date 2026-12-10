typedef float f32;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct RegistryOwner {
    char pad_00[0x24];
    void *field_24;
} RegistryOwner;

typedef struct RegistrySlot {
    void *field_00;
    RegistryOwner *field_04;
    void *field_08;
    u8 field_0C;
    char pad_0D[3];
} RegistrySlot;

typedef struct RegistryEntry {
    char pad_00[0x24];
    void *field_24;
    char pad_28[8];
    s16 field_30;
    char pad_32[0x32];
    char data_64[4];
} RegistryEntry;

typedef struct PositionObject {
    char pad_00[0x3C];
    Vec3f position;
} PositionObject;

typedef struct TaskPayload {
    char pad_00[4];
    PositionObject *object;
    s32 mode;
    Vec3f target;
    s16 frame_count;
    char pad_1E[2];
    Vec3f delta;
    Vec3f vector;
    s16 reversed;
} TaskPayload;

typedef struct TaskInner {
    char pad_00[0x4C];
    TaskPayload *payload;
} TaskInner;

typedef struct TaskObject {
    char pad_00[0x18];
    u8 flags;
    u8 state;
    char pad_1A[0xA];
    TaskInner *inner;
} TaskObject;

typedef struct InitState {
    char pad_00[8];
    u32 flags;
} InitState;

extern InitState battle_stage_state;
extern RegistrySlot battle_light_registry[];
extern PositionObject *battle_descriptor_registry_entry(s32 index);
extern void *battle_light_registry_get_value(s32 index);
extern void battle_vector_copy(f32 *src, f32 *dst);
extern void vec3_advance_with_endpoint_mode(TaskPayload *payload, void *arg);

void battle_object_glide_task(TaskObject *task)
{
    RegistryEntry *entry;
    TaskPayload *payload;

    if ((battle_stage_state.flags & 0x02000000) != 0) {
        return;
    }

    payload = task->inner->payload;
    entry = (RegistryEntry *)battle_light_registry[0].field_04->field_24;

    switch (task->state) {
    case 0: {
        PositionObject *object;

        payload->object = battle_descriptor_registry_entry(0);
        battle_vector_copy(&payload->object->position.x, &payload->vector.x);
        object = payload->object;
        {
            f32 dx = payload->target.x - object->position.x;
            f32 dy = payload->target.y - object->position.y;
            f32 dz = payload->target.z - object->position.z;
            payload->delta.x = dx / (f32)payload->frame_count;
            payload->delta.y = dy / (f32)payload->frame_count;
            payload->delta.z = dz / (f32)payload->frame_count;
        }
        if (payload->mode == 1) {
            battle_vector_copy(&payload->target.x, &payload->object->position.x);
            payload->delta.x = -1.0f * payload->delta.x;
            payload->delta.y = -1.0f * payload->delta.y;
            payload->delta.z = -1.0f * payload->delta.z;
            payload->reversed = 1;
        } else {
            payload->reversed = 0;
        }
        task->state = 1;
        /* Initialization also performs the state-1 update. */
    }
    case 1:
        if (battle_light_registry_get_value(entry->field_30) == 0) {
            vec3_advance_with_endpoint_mode(payload, entry->data_64);
        }
        break;
    case 2:
        break;
    case 3:
        task->flags |= 0x40;
        break;
    }
}
