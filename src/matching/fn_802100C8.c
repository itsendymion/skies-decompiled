typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn802100C8Object {
    u32 field_00;
    u32 field_04;
    u16 field_08;
    u16 field_0A;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
    u16 identifier;
    u16 field_1A;
    s32 field_1C;
    f32 first;
    f32 second;
    f32 third;
    u32 field_2C;
    u32 field_30;
    u32 field_34;
    s32 field_38;
    s32 field_3C;
    u32 field_40;
} Fn802100C8Object;

typedef struct Fn802100C8Record {
    s32 active;
    u32 field_04;
    void* handle;
    Fn802100C8Object* object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    Fn802100C8Object* object_2C;
    Fn802100C8Object* object_30;
} Fn802100C8Record;

typedef struct Fn802100C8EntityState {
    u32 field_00;
    u32 field_04;
    void* activeObject;
} Fn802100C8EntityState;

typedef struct Fn802100C8Entity {
    u8 unknown_000[0x1D8];
    Fn802100C8EntityState* state;
} Fn802100C8Entity;

typedef struct Fn802100C8Lookup {
    u8 unknown_00[0x24];
    Fn802100C8Entity* entity;
} Fn802100C8Lookup;

typedef struct Fn802100C8Global {
    u8 unknown_00[8];
    s16 nextId;
} Fn802100C8Global;

extern Fn802100C8Global field_script_state;
extern Fn802100C8Entity* player_actor;
extern char lbl_802D6658[];

extern Fn802100C8Lookup* field_index_spawned_object(u32 identifier);
extern void* script_slot_object_post(Fn802100C8Record* record, u32 identifier);
extern void* arena_allocate_counted_list0(u32 count, u32 size);
extern void debug_print_compiled_out(char* format, ...);
extern void script_command_post_object(Fn802100C8Record* record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        Fn802100C8Object* object);
extern void script_task_record_insert(Fn802100C8Record* record);

s32 script_object_queue_tag22(u32 identifier, s32 field_1C, s32 field_38, s32 field_3C,
                f32 first, f32 second, f32 third) {
    Fn802100C8Record record;
    Fn802100C8Record oldRecord;
    Fn802100C8Object* object;
    Fn802100C8Entity* entity;
    u16 shortIdentifier;

    shortIdentifier = (u16)identifier;
    if (shortIdentifier == 0xFFFF) {
        entity = player_actor;
    } else {
        Fn802100C8Lookup* lookup = field_index_spawned_object(shortIdentifier);

        if (lookup == 0) {
            goto create_object;
        }
        entity = lookup->entity;
    }

    if (entity != 0 && entity->state->activeObject == 0) {
        if (script_slot_object_post(&oldRecord, shortIdentifier) != 0) {
            oldRecord.field_18 = 0x1A;
            oldRecord.active = 1;
            oldRecord.field_1C = 0;
            oldRecord.field_10 = 0;
            script_task_record_insert(&oldRecord);
        }
    }

create_object:
    object = arena_allocate_counted_list0(1, sizeof(Fn802100C8Object));
    if (object == 0) {
        debug_print_compiled_out(lbl_802D6658);
    }

    record.object_30 = object;
    object->identifier = identifier;
    object->field_1C = (s16)field_1C;
    object->first = first;
    object->second = second;
    object->third = third;
    object->field_38 = (s16)field_38;
    object->field_3C = (s16)field_3C;

    if (object->field_38 == 0x7FFFFFFF) {
        object->field_38 = 0;
    }
    if (object->field_1C == 0x7FFFFFFF) {
        object->field_1C = 0;
    }
    object->field_00 = 0;

    script_command_post_object(&record, 6, object->identifier, 0x22,
                field_script_state.nextId, object);
    record.field_18 = 0x86;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
