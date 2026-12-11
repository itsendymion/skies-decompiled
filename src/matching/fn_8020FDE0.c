typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptObjectQueueTag13Object {
    u32 state;
    u8 unknown_04[0x14];
    u16 identifier;
    u16 field_1A;
    u32 field_1C;
    u32 field_20;
    f32 amount;
    u8 unknown_28[0x1C];
} ScriptObjectQueueTag13Object;

typedef struct ScriptObjectQueueTag13Record {
    s32 active;
    u32 field_04;
    void *handle;
    ScriptObjectQueueTag13Object *object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    ScriptObjectQueueTag13Object *object_2C;
    ScriptObjectQueueTag13Object *object_30;
} ScriptObjectQueueTag13Record;

typedef struct ScriptObjectQueueTag13EntityState {
    u32 field_00;
    u32 field_04;
    void *activeObject;
} ScriptObjectQueueTag13EntityState;

typedef struct ScriptObjectQueueTag13Entity {
    u8 unknown_000[0x1D8];
    ScriptObjectQueueTag13EntityState *state;
} ScriptObjectQueueTag13Entity;

typedef struct ScriptObjectQueueTag13Lookup {
    u8 unknown_00[0x24];
    ScriptObjectQueueTag13Entity *entity;
} ScriptObjectQueueTag13Lookup;

typedef struct ScriptObjectQueueTag13Global {
    u8 unknown_00[8];
    s16 nextId;
} ScriptObjectQueueTag13Global;

extern ScriptObjectQueueTag13Global field_script_state;
extern ScriptObjectQueueTag13Entity *player_actor;
extern const f32 lbl_8034C2C4;

extern ScriptObjectQueueTag13Lookup *field_index_spawned_object(u32 identifier);
extern void *script_slot_object_post(ScriptObjectQueueTag13Record *record, u16 identifier);
extern ScriptObjectQueueTag13Object *arena_allocate_counted_list0(u32 count, u32 size);
extern void script_command_post_object(ScriptObjectQueueTag13Record *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptObjectQueueTag13Object *object);
extern void script_task_record_insert(ScriptObjectQueueTag13Record *record);

s32 script_object_queue_tag13(u32 identifier, u32 field_1C, u32 field_20, s32 amount)
{
    ScriptObjectQueueTag13Record record;
    ScriptObjectQueueTag13Record prerequisite;
    ScriptObjectQueueTag13Object *object;
    ScriptObjectQueueTag13Entity *entity;

    if ((u16)identifier == 0xFFFF) {
        entity = player_actor;
    } else {
        ScriptObjectQueueTag13Lookup *lookup = field_index_spawned_object(identifier);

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
    object = arena_allocate_counted_list0(1, sizeof(ScriptObjectQueueTag13Object));
    if (object == 0) {
        return 0;
    }

    record.object_30 = object;
    object->identifier = identifier;
    object->field_1C = field_1C;
    object->field_20 = field_20;
    object->amount = (f32)amount / lbl_8034C2C4;
    object->state = 0;
    script_command_post_object(&record, 6, object->identifier, 0x13,
                field_script_state.nextId, object);
    record.field_18 = 0x1D;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
