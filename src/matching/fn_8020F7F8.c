typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptObjectQueueTag0fObject {
    u32 state;
    u8 unknown_04[0x14];
    u16 value;
    u16 field_1A;
    void *owner;
    u8 unknown_20[0x24];
} ScriptObjectQueueTag0fObject;

typedef struct ScriptObjectQueueTag0fRecord {
    s32 active;
    u32 field_04;
    void *handle;
    ScriptObjectQueueTag0fObject *object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    ScriptObjectQueueTag0fObject *object_2C;
    ScriptObjectQueueTag0fObject *object_30;
} ScriptObjectQueueTag0fRecord;

typedef struct ScriptObjectQueueTag0fEntityState {
    u32 field_00;
    u32 field_04;
    void *activeObject;
} ScriptObjectQueueTag0fEntityState;

typedef struct ScriptObjectQueueTag0fEntity {
    u8 unknown_000[0x1D8];
    ScriptObjectQueueTag0fEntityState *state;
} ScriptObjectQueueTag0fEntity;

typedef struct ScriptObjectQueueTag0fLookup {
    u8 unknown_00[0x24];
    ScriptObjectQueueTag0fEntity *entity;
} ScriptObjectQueueTag0fLookup;

typedef struct ScriptObjectQueueTag0fGlobal {
    u8 unknown_00[8];
    s16 nextId;
} ScriptObjectQueueTag0fGlobal;

extern ScriptObjectQueueTag0fGlobal field_script_state;
extern ScriptObjectQueueTag0fEntity *player_actor;

extern void resource_slots_post_create(u32 tag, u32 value);
extern ScriptObjectQueueTag0fLookup *field_index_spawned_object(u32 identifier);
extern void *script_slot_object_post(ScriptObjectQueueTag0fRecord *record, u16 identifier);
extern ScriptObjectQueueTag0fObject *arena_allocate_counted_list0(u32 count, u32 size);
extern void script_command_post_object(ScriptObjectQueueTag0fRecord *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptObjectQueueTag0fObject *object);
extern void script_task_record_insert(ScriptObjectQueueTag0fRecord *record);

s32 script_object_queue_tag0f(u32 value, void *owner)
{
    ScriptObjectQueueTag0fRecord record;
    ScriptObjectQueueTag0fRecord prerequisite;
    ScriptObjectQueueTag0fObject *object;
    ScriptObjectQueueTag0fEntity *entity;

    if (value == 0x10000) {
        resource_slots_post_create(0x2A, (u32)owner);
        return 1;
    }

    if ((u16)value == 0xFFFF) {
        entity = player_actor;
    } else {
        ScriptObjectQueueTag0fLookup *lookup = field_index_spawned_object(value);

        if (lookup == 0) {
            goto create_object;
        }
        entity = lookup->entity;
    }

    if (entity != 0 && entity->state->activeObject == 0) {
        if (script_slot_object_post(&prerequisite, value) != 0) {
            prerequisite.field_18 = 0x1A;
            prerequisite.active = 1;
            prerequisite.field_1C = 0;
            prerequisite.field_10 = 0;
            script_task_record_insert(&prerequisite);
        }
    }

create_object:
    object = arena_allocate_counted_list0(1, sizeof(ScriptObjectQueueTag0fObject));
    if (object == 0) {
        return 0;
    }

    record.object_30 = object;
    object->value = value;
    object->owner = owner;
    object->state = 0;
    script_command_post_object(&record, 6, object->value, 0xF,
                field_script_state.nextId, object);
    record.field_18 = 0x2A;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
