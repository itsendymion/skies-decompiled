typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn8020EF30Object {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    u32 field_1C;
    u8 pad_20[0x24];
} Fn8020EF30Object;

typedef struct Fn8020EF30Record {
    s32 active;
    u32 field_04;
    void *handle;
    Fn8020EF30Object *object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    Fn8020EF30Object *object_2C;
    Fn8020EF30Object *object_30;
} Fn8020EF30Record;

typedef struct Fn8020EF30Global {
    u8 pad_00[8];
    s16 nextId;
} Fn8020EF30Global;

extern Fn8020EF30Global field_script_state;
extern Fn8020EF30Object *arena_allocate_counted_list0(u32 count, u32 size);
extern void script_command_post_object(Fn8020EF30Record *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        Fn8020EF30Object *object);
extern void script_task_record_insert(Fn8020EF30Record *record);

s32 script_request_queue(u32 identifier)
{
    Fn8020EF30Record record;
    Fn8020EF30Object *object;

    object = arena_allocate_counted_list0(1, sizeof(Fn8020EF30Object));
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
    Fn8020EF30Record record;
    Fn8020EF30Object *object;

    object = arena_allocate_counted_list0(1, sizeof(Fn8020EF30Object));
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
