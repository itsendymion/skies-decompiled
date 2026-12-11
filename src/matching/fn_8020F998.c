typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptObjectQueueTag0aVector {
    f32 x;
    f32 y;
    f32 z;
} ScriptObjectQueueTag0aVector;

typedef struct ScriptObjectQueueTag0aObject {
    u32 state;
    u8 unknown_04[0x10];
    u32 enabled;
    u16 identifier;
    u16 field_1A;
    ScriptObjectQueueTag0aVector position;
    u32 field_28;
    u32 field_2C;
    u32 field_30;
    f32 amount;
    u8 unknown_38[0x0C];
} ScriptObjectQueueTag0aObject;

typedef struct ScriptObjectQueueTag0aRecord {
    s32 active;
    u32 field_04;
    void *handle;
    ScriptObjectQueueTag0aObject *object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    ScriptObjectQueueTag0aObject *object_2C;
    ScriptObjectQueueTag0aObject *object_30;
} ScriptObjectQueueTag0aRecord;

typedef struct ScriptObjectQueueTag0aEntityState {
    u32 field_00;
    u32 field_04;
    void *activeObject;
} ScriptObjectQueueTag0aEntityState;

typedef struct ScriptObjectQueueTag0aEntity {
    u8 unknown_000[0x1D8];
    ScriptObjectQueueTag0aEntityState *state;
} ScriptObjectQueueTag0aEntity;

typedef struct ScriptObjectQueueTag0aLookup {
    u8 unknown_00[0x24];
    ScriptObjectQueueTag0aEntity *entity;
} ScriptObjectQueueTag0aLookup;

typedef struct ScriptObjectQueueTag0aGlobal {
    u8 unknown_00[8];
    s16 nextId;
} ScriptObjectQueueTag0aGlobal;

extern ScriptObjectQueueTag0aGlobal field_script_state;
extern ScriptObjectQueueTag0aEntity *player_actor;
extern const f32 lbl_8034C2C4;

extern ScriptObjectQueueTag0aLookup *field_index_spawned_object(u32 identifier);
extern void *script_slot_object_post(ScriptObjectQueueTag0aRecord *record, u16 identifier);
extern ScriptObjectQueueTag0aObject *arena_allocate_counted_list0(u32 count, u32 size);
extern void script_command_post_object(ScriptObjectQueueTag0aRecord *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptObjectQueueTag0aObject *object);
extern void script_task_record_insert(ScriptObjectQueueTag0aRecord *record);

s32 script_object_queue_tag0a(u32 identifier, const ScriptObjectQueueTag0aVector *position,
                u32 field_28, u32 field_2C, u32 field_30, s32 amount)
{
    ScriptObjectQueueTag0aRecord record;
    ScriptObjectQueueTag0aRecord prerequisite;
    ScriptObjectQueueTag0aObject *object;
    ScriptObjectQueueTag0aEntity *entity;

    if ((u16)identifier == 0xFFFF) {
        entity = player_actor;
    } else {
        ScriptObjectQueueTag0aLookup *lookup = field_index_spawned_object(identifier);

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
    object = arena_allocate_counted_list0(1, sizeof(ScriptObjectQueueTag0aObject));
    if (object == 0) {
        return 0;
    }

    record.object_30 = object;
    object->identifier = identifier;
    object->position.x = position->x;
    object->position.y = position->y;
    object->position.z = position->z;
    object->field_28 = field_28;
    object->field_2C = field_2C;
    object->field_30 = field_30;
    object->amount = (f32)amount / lbl_8034C2C4;
    object->state = 0;
    object->enabled = 1;
    script_command_post_object(&record, 6, object->identifier, 0xA,
                field_script_state.nextId, object);
    record.field_18 = 0x24;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
