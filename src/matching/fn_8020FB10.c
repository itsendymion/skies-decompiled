typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptObjectQueueTag20Object {
    u32 state;
    u8 unknown_04[0x14];
    u16 identifier;
    u16 field_1A;
    u32 field_1C;
    u32 field_20;
    f32 amount;
    f32 value;
    u32 field_2C;
    u8 unknown_30[0x14];
} ScriptObjectQueueTag20Object;

typedef struct ScriptObjectQueueTag20Record {
    s32 active;
    u32 field_04;
    void *handle;
    ScriptObjectQueueTag20Object *object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    ScriptObjectQueueTag20Object *object_2C;
    ScriptObjectQueueTag20Object *object_30;
} ScriptObjectQueueTag20Record;

typedef struct ScriptObjectQueueTag20EntityState {
    u32 field_00;
    u32 field_04;
    void *activeObject;
} ScriptObjectQueueTag20EntityState;

typedef struct ScriptObjectQueueTag20Entity {
    u8 unknown_000[0x1D8];
    ScriptObjectQueueTag20EntityState *state;
} ScriptObjectQueueTag20Entity;

typedef struct ScriptObjectQueueTag20Lookup {
    u8 unknown_00[0x24];
    ScriptObjectQueueTag20Entity *entity;
} ScriptObjectQueueTag20Lookup;

typedef struct ScriptObjectQueueTag20Global {
    u8 unknown_00[8];
    s16 nextId;
} ScriptObjectQueueTag20Global;

extern ScriptObjectQueueTag20Global field_script_state;
extern ScriptObjectQueueTag20Entity *player_actor;
extern const f32 lbl_8034C2C4;

extern ScriptObjectQueueTag20Lookup *field_index_spawned_object(u32 identifier);
extern void *script_slot_object_post(ScriptObjectQueueTag20Record *record, u16 identifier);
extern ScriptObjectQueueTag20Object *arena_allocate_counted_list0(u32 count, u32 size);
extern void script_command_post_object(ScriptObjectQueueTag20Record *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptObjectQueueTag20Object *object);
extern void script_task_record_insert(ScriptObjectQueueTag20Record *record);

s32 script_object_queue_tag20(u32 identifier, u32 field_1C, u32 field_20,
                s32 amount, u32 field_2C, f32 value)
{
    ScriptObjectQueueTag20Record record;
    ScriptObjectQueueTag20Record prerequisite;
    ScriptObjectQueueTag20Object *object;
    ScriptObjectQueueTag20Entity *entity;

    if ((u16)identifier == 0xFFFF) {
        entity = player_actor;
    } else {
        ScriptObjectQueueTag20Lookup *lookup = field_index_spawned_object(identifier);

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
    object = arena_allocate_counted_list0(1, sizeof(ScriptObjectQueueTag20Object));
    if (object == 0) {
        return 0;
    }

    record.object_30 = object;
    object->identifier = identifier;
    object->field_1C = field_1C;
    object->field_20 = field_20;
    object->amount = (f32)amount / lbl_8034C2C4;
    object->value = value;
    object->field_2C = field_2C;
    object->state = 0;
    script_command_post_object(&record, 6, object->identifier, 0x20,
                field_script_state.nextId, object);
    record.field_18 = 0x1D;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
