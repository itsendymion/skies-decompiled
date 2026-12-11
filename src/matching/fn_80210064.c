typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptPrerequisiteQueueRecord {
    s32 active;
    u32 field_04;
    u32 field_08;
    void* object;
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
} ScriptPrerequisiteQueueRecord;

extern void* script_slot_object_post(ScriptPrerequisiteQueueRecord* record, u32 identifier);
extern void script_task_record_insert(ScriptPrerequisiteQueueRecord* record);

s32 script_prerequisite_queue(u32 identifier) {
    ScriptPrerequisiteQueueRecord record;

    if (script_slot_object_post(&record, (u16)identifier) == 0) {
        return 0;
    }

    record.field_18 = 0x1A;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
