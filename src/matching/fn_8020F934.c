typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptTaskQueueTag0dRecord {
    s32 active;
    u32 field_04;
    u32 field_08;
    void *object;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    u32 field_30;
} ScriptTaskQueueTag0dRecord;

extern void *script_object_post_tag0d(ScriptTaskQueueTag0dRecord *record, u32 identifier);
extern void script_task_record_insert(ScriptTaskQueueTag0dRecord *record);

s32 script_task_queue_tag0d(u32 identifier)
{
    ScriptTaskQueueTag0dRecord record;

    if (script_object_post_tag0d(&record, (u16)identifier) == 0) {
        return 0;
    }

    record.field_18 = 0x29;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
