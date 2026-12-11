typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptRequestQueueObject {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    u32 field_1C;
    u8 pad_20[0x24];
} ScriptRequestQueueObject;

typedef struct ScriptRequestQueueRecord {
    s32 active;
    u32 field_04;
    void *handle;
    ScriptRequestQueueObject *object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    ScriptRequestQueueObject *object_2C;
    ScriptRequestQueueObject *object_30;
} ScriptRequestQueueRecord;

typedef struct ScriptRequestQueueGlobal {
    u8 pad_00[8];
    s16 nextId;
} ScriptRequestQueueGlobal;

extern ScriptRequestQueueGlobal field_script_state;
extern ScriptRequestQueueObject *arena_allocate_counted_list0(u32 count, u32 size);
extern void script_command_post_object(ScriptRequestQueueRecord *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptRequestQueueObject *object);
extern void script_task_record_insert(ScriptRequestQueueRecord *record);

s32 script_request_queue(u32 identifier)
{
    ScriptRequestQueueRecord record;
    ScriptRequestQueueObject *object;

    object = arena_allocate_counted_list0(1, sizeof(ScriptRequestQueueObject));
    if (object == 0) {
        return 0;
    }

    record.object_30 = object;
    object->identifier = identifier;
    object->field_1C = object->identifier;
    object->state = 0;
    script_command_post_object(&record, 9, object->identifier, 2,
                field_script_state.nextId, object);
    record.field_18 = 99;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}

s32 script_request_queue_tag1(u32 identifier)
{
    ScriptRequestQueueRecord record;
    ScriptRequestQueueObject *object;

    object = arena_allocate_counted_list0(1, sizeof(ScriptRequestQueueObject));
    if (object == 0) {
        return 0;
    }

    record.object_30 = object;
    object->identifier = identifier;
    object->field_1C = object->identifier;
    object->state = 0;
    script_command_post_object(&record, 9, object->identifier, 1,
                field_script_state.nextId, object);
    record.field_18 = 98;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
