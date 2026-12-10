typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn8020F934Record {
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
} Fn8020F934Record;

extern void *script_object_post_tag0d(Fn8020F934Record *record, u32 identifier);
extern void script_task_record_insert(Fn8020F934Record *record);

s32 script_task_queue_tag0d(u32 identifier)
{
    Fn8020F934Record record;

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
