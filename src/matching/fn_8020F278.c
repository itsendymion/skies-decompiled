typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8020F278Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn8020F278Vector;

typedef struct Fn8020F278Object {
    u32 state;
    u8 unknown_04[0x14];
    u16 value;
    u16 identifier;
    void *owner;
    Fn8020F278Vector position;
    Fn8020F278Vector rotation;
    u8 unknown_38[0x0C];
} Fn8020F278Object;

typedef struct Fn8020F278Record {
    s32 active;
    u32 field_04;
    void *handle;
    Fn8020F278Object *object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    Fn8020F278Object *object_2C;
    Fn8020F278Object *object_30;
} Fn8020F278Record;

typedef struct Fn8020F278EntityState {
    u32 field_00;
    u32 field_04;
    void *activeObject;
} Fn8020F278EntityState;

typedef struct Fn8020F278Entity {
    u8 unknown_000[0x1D8];
    Fn8020F278EntityState *state;
} Fn8020F278Entity;

typedef struct Fn8020F278Lookup {
    u8 unknown_00[0x24];
    Fn8020F278Entity *entity;
} Fn8020F278Lookup;

typedef struct Fn8020F278Global {
    u8 unknown_00[8];
    s16 nextId;
} Fn8020F278Global;

extern Fn8020F278Global field_script_state;
extern Fn8020F278Entity *player_actor;

extern Fn8020F278Lookup *field_index_spawned_object(u32 identifier);
extern void *script_slot_object_post(Fn8020F278Record *record, u16 identifier);
extern Fn8020F278Object *arena_allocate_counted_list0(u32 count, u32 size);
extern void script_command_post_object(Fn8020F278Record *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        Fn8020F278Object *object);
extern void script_task_record_insert(Fn8020F278Record *record);

s32 script_object_queue_tag19(u32 value, void *owner, u32 identifier,
                const Fn8020F278Vector *position,
                const Fn8020F278Vector *rotation)
{
    Fn8020F278Record record;
    Fn8020F278Record prerequisite;
    Fn8020F278Object *object;
    Fn8020F278Entity *entity;

    if ((u16)identifier == 0xFFFF) {
        entity = player_actor;
    } else {
        Fn8020F278Lookup *lookup = field_index_spawned_object(identifier);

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
    object = arena_allocate_counted_list0(1, sizeof(Fn8020F278Object));
    if (object == 0) {
        return 0;
    }

    record.object_30 = object;
    object->value = value;
    object->owner = owner;
    object->identifier = identifier;
    object->position.x = position->x;
    object->position.y = position->y;
    object->position.z = position->z;
    object->rotation.x = rotation->x;
    object->rotation.y = rotation->y;
    object->rotation.z = rotation->z;
    object->state = 0;
    script_command_post_object(&record, 6, object->identifier, 0x19,
                field_script_state.nextId, object);
    record.field_18 = 0x6A;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
