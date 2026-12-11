typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptObjectQueueTag19Vector {
    f32 x;
    f32 y;
    f32 z;
} ScriptObjectQueueTag19Vector;

typedef struct ScriptObjectQueueTag19Object {
    u32 state;
    u8 unknown_04[0x14];
    u16 value;
    u16 identifier;
    void *owner;
    ScriptObjectQueueTag19Vector position;
    ScriptObjectQueueTag19Vector rotation;
    u8 unknown_38[0x0C];
} ScriptObjectQueueTag19Object;

typedef struct ScriptObjectQueueTag19Record {
    s32 active;
    u32 field_04;
    void *handle;
    ScriptObjectQueueTag19Object *object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    ScriptObjectQueueTag19Object *object_2C;
    ScriptObjectQueueTag19Object *object_30;
} ScriptObjectQueueTag19Record;

typedef struct ScriptObjectQueueTag19EntityState {
    u32 field_00;
    u32 field_04;
    void *activeObject;
} ScriptObjectQueueTag19EntityState;

typedef struct ScriptObjectQueueTag19Entity {
    u8 unknown_000[0x1D8];
    ScriptObjectQueueTag19EntityState *state;
} ScriptObjectQueueTag19Entity;

typedef struct ScriptObjectQueueTag19Lookup {
    u8 unknown_00[0x24];
    ScriptObjectQueueTag19Entity *entity;
} ScriptObjectQueueTag19Lookup;

typedef struct ScriptObjectQueueTag19Global {
    u8 unknown_00[8];
    s16 nextId;
} ScriptObjectQueueTag19Global;

extern ScriptObjectQueueTag19Global field_script_state;
extern ScriptObjectQueueTag19Entity *player_actor;

extern ScriptObjectQueueTag19Lookup *field_index_spawned_object(u32 identifier);
extern void *script_slot_object_post(ScriptObjectQueueTag19Record *record, u16 identifier);
extern ScriptObjectQueueTag19Object *arena_allocate_counted_list0(u32 count, u32 size);
extern void script_command_post_object(ScriptObjectQueueTag19Record *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptObjectQueueTag19Object *object);
extern void script_task_record_insert(ScriptObjectQueueTag19Record *record);

s32 script_object_queue_tag19(u32 value, void *owner, u32 identifier,
                const ScriptObjectQueueTag19Vector *position,
                const ScriptObjectQueueTag19Vector *rotation)
{
    ScriptObjectQueueTag19Record record;
    ScriptObjectQueueTag19Record prerequisite;
    ScriptObjectQueueTag19Object *object;
    ScriptObjectQueueTag19Entity *entity;

    if ((u16)identifier == 0xFFFF) {
        entity = player_actor;
    } else {
        ScriptObjectQueueTag19Lookup *lookup = field_index_spawned_object(identifier);

        if (lookup == 0) {
            goto create_object;
        }
        entity = lookup->entity;
    }

    if (entity != 0 && entity->state->activeObject == 0) {
        if (script_slot_object_post(&prerequisite, identifier) != 0) {
            prerequisite.field_18 = 0x1A;
            prerequisite.active = 1;
            prerequisite.field_1C = 0;
            prerequisite.field_10 = 0;
            script_task_record_insert(&prerequisite);
        }
    }

create_object:
    object = arena_allocate_counted_list0(1, sizeof(ScriptObjectQueueTag19Object));
    if (object == 0) {
        return 0;
    }

    record.object_30 = object;
    object->value = value;
    object->owner = owner;
    object->identifier = identifier;
    object->position.x = position->x;
    object->position.y = position->y;
    object->position.z = position->z;
    object->rotation.x = rotation->x;
    object->rotation.y = rotation->y;
    object->rotation.z = rotation->z;
    object->state = 0;
    script_command_post_object(&record, 6, object->identifier, 0x19,
                field_script_state.nextId, object);
    record.field_18 = 0x6A;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
