typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptObjectQueueTag12Object {
    u32 state;
    u8 unknown_04[0x14];
    u16 identifier;
    u16 field_1A;
    u32 field_1C;
    u32 field_20;
    f32 amount;
    u8 unknown_28[0x1C];
} ScriptObjectQueueTag12Object;

typedef struct ScriptObjectQueueTag12Record {
    s32 active;
    u32 field_04;
    void *handle;
    ScriptObjectQueueTag12Object *object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    ScriptObjectQueueTag12Object *object_2C;
    ScriptObjectQueueTag12Object *object_30;
} ScriptObjectQueueTag12Record;

typedef struct ScriptObjectQueueTag12EntityState {
    u32 field_00;
    u32 field_04;
    void *activeObject;
} ScriptObjectQueueTag12EntityState;

typedef struct ScriptObjectQueueTag12Entity {
    u8 unknown_000[0x1D8];
    ScriptObjectQueueTag12EntityState *state;
} ScriptObjectQueueTag12Entity;

typedef struct ScriptObjectQueueTag12Lookup {
    u8 unknown_00[0x24];
    ScriptObjectQueueTag12Entity *entity;
} ScriptObjectQueueTag12Lookup;

typedef struct ScriptObjectQueueTag12Global {
    u8 unknown_00[8];
    s16 nextId;
} ScriptObjectQueueTag12Global;

extern ScriptObjectQueueTag12Global field_script_state;
extern ScriptObjectQueueTag12Entity *player_actor;
extern const f32 lbl_8034C2C4;

extern ScriptObjectQueueTag12Lookup *field_index_spawned_object(u32 identifier);
extern void *script_slot_object_post(ScriptObjectQueueTag12Record *record, u16 identifier);
extern ScriptObjectQueueTag12Object *arena_allocate_counted_list0(u32 count, u32 size);
extern void script_command_post_object(ScriptObjectQueueTag12Record *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptObjectQueueTag12Object *object);
extern void script_task_record_insert(ScriptObjectQueueTag12Record *record);

s32 script_object_queue_tag12(u32 identifier, u32 field_1C, u32 field_20, s32 amount)
{
    ScriptObjectQueueTag12Record record;
    ScriptObjectQueueTag12Record prerequisite;
    ScriptObjectQueueTag12Object *object;
    ScriptObjectQueueTag12Entity *entity;

    if ((u16)identifier == 0xFFFF) {
        entity = player_actor;
    } else {
        ScriptObjectQueueTag12Lookup *lookup = field_index_spawned_object(identifier);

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
    object = arena_allocate_counted_list0(1, sizeof(ScriptObjectQueueTag12Object));
    if (object == 0) {
        return 0;
    }

    record.object_30 = object;
    object->identifier = identifier;
    object->field_1C = field_1C;
    object->field_20 = field_20;
    object->amount = (f32)amount / lbl_8034C2C4;
    object->state = 0;
    script_command_post_object(&record, 6, object->identifier, 0x12,
                field_script_state.nextId, object);
    record.field_18 = 0x1C;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
