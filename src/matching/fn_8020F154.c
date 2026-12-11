typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptObjectQueueTag1aObject {
    u32 state;
    u8 unknown_04[0x14];
    u16 value;
    u16 identifier;
    u8 unknown_1C[0x28];
} ScriptObjectQueueTag1aObject;

typedef struct ScriptObjectQueueTag1aRecord {
    s32 active;
    u32 field_04;
    void *handle;
    ScriptObjectQueueTag1aObject *object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    ScriptObjectQueueTag1aObject *object_2C;
    ScriptObjectQueueTag1aObject *object_30;
} ScriptObjectQueueTag1aRecord;

typedef struct ScriptObjectQueueTag1aEntityState {
    u32 field_00;
    u32 field_04;
    void *activeObject;
} ScriptObjectQueueTag1aEntityState;

typedef struct ScriptObjectQueueTag1aEntity {
    u8 unknown_000[0x1D8];
    ScriptObjectQueueTag1aEntityState *state;
} ScriptObjectQueueTag1aEntity;

typedef struct ScriptObjectQueueTag1aLookup {
    u8 unknown_00[0x24];
    ScriptObjectQueueTag1aEntity *entity;
} ScriptObjectQueueTag1aLookup;

typedef struct ScriptObjectQueueTag1aGlobal {
    u8 unknown_00[8];
    s16 nextId;
} ScriptObjectQueueTag1aGlobal;

extern ScriptObjectQueueTag1aGlobal field_script_state;
extern ScriptObjectQueueTag1aEntity *player_actor;

extern ScriptObjectQueueTag1aLookup *field_index_spawned_object(u32 identifier);
extern void *script_slot_object_post(ScriptObjectQueueTag1aRecord *record, u16 identifier);
extern ScriptObjectQueueTag1aObject *arena_allocate_counted_list0(u32 count, u32 size);
extern void script_command_post_object(ScriptObjectQueueTag1aRecord *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptObjectQueueTag1aObject *object);
extern void script_task_record_insert(ScriptObjectQueueTag1aRecord *record);

s32 script_object_queue_tag1a(u32 value, u32 identifier)
{
    ScriptObjectQueueTag1aRecord record;
    ScriptObjectQueueTag1aRecord prerequisite;
    ScriptObjectQueueTag1aObject *object;
    ScriptObjectQueueTag1aEntity *entity;

    if ((u16)identifier == 0xFFFF) {
        entity = player_actor;
    } else {
        ScriptObjectQueueTag1aLookup *lookup = field_index_spawned_object(identifier);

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
    object = arena_allocate_counted_list0(1, sizeof(ScriptObjectQueueTag1aObject));
    if (object == 0) {
        return 0;
    }

    record.object_30 = object;
    object->value = value;
    object->identifier = identifier;
    object->state = 0;
    script_command_post_object(&record, 6, object->identifier, 0x1A,
                field_script_state.nextId, object);
    record.field_18 = 0x6B;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
