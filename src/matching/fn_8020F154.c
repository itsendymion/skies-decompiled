typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn8020F154Object {
    u32 state;
    u8 unknown_04[0x14];
    u16 value;
    u16 identifier;
    u8 unknown_1C[0x28];
} Fn8020F154Object;

typedef struct Fn8020F154Record {
    s32 active;
    u32 field_04;
    void *handle;
    Fn8020F154Object *object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    Fn8020F154Object *object_2C;
    Fn8020F154Object *object_30;
} Fn8020F154Record;

typedef struct Fn8020F154EntityState {
    u32 field_00;
    u32 field_04;
    void *activeObject;
} Fn8020F154EntityState;

typedef struct Fn8020F154Entity {
    u8 unknown_000[0x1D8];
    Fn8020F154EntityState *state;
} Fn8020F154Entity;

typedef struct Fn8020F154Lookup {
    u8 unknown_00[0x24];
    Fn8020F154Entity *entity;
} Fn8020F154Lookup;

typedef struct Fn8020F154Global {
    u8 unknown_00[8];
    s16 nextId;
} Fn8020F154Global;

extern Fn8020F154Global field_script_state;
extern Fn8020F154Entity *player_actor;

extern Fn8020F154Lookup *field_index_spawned_object(u32 identifier);
extern void *script_slot_object_post(Fn8020F154Record *record, u16 identifier);
extern Fn8020F154Object *arena_allocate_counted_list0(u32 count, u32 size);
extern void script_command_post_object(Fn8020F154Record *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        Fn8020F154Object *object);
extern void script_task_record_insert(Fn8020F154Record *record);

s32 script_object_queue_tag1a(u32 value, u32 identifier)
{
    Fn8020F154Record record;
    Fn8020F154Record prerequisite;
    Fn8020F154Object *object;
    Fn8020F154Entity *entity;

    if ((u16)identifier == 0xFFFF) {
        entity = player_actor;
    } else {
        Fn8020F154Lookup *lookup = field_index_spawned_object(identifier);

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
    object = arena_allocate_counted_list0(1, sizeof(Fn8020F154Object));
    if (object == 0) {
        return 0;
    }

    record.object_30 = object;
    object->value = value;
    object->identifier = identifier;
    object->state = 0;
    script_command_post_object(&record, 6, object->identifier, 0x1A,
                field_script_state.nextId, object);
    record.field_18 = 0x6B;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
