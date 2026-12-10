typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8020F998Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn8020F998Vector;

typedef struct Fn8020F998Object {
    u32 state;
    u8 unknown_04[0x10];
    u32 enabled;
    u16 identifier;
    u16 field_1A;
    Fn8020F998Vector position;
    u32 field_28;
    u32 field_2C;
    u32 field_30;
    f32 amount;
    u8 unknown_38[0x0C];
} Fn8020F998Object;

typedef struct Fn8020F998Record {
    s32 active;
    u32 field_04;
    void *handle;
    Fn8020F998Object *object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    Fn8020F998Object *object_2C;
    Fn8020F998Object *object_30;
} Fn8020F998Record;

typedef struct Fn8020F998EntityState {
    u32 field_00;
    u32 field_04;
    void *activeObject;
} Fn8020F998EntityState;

typedef struct Fn8020F998Entity {
    u8 unknown_000[0x1D8];
    Fn8020F998EntityState *state;
} Fn8020F998Entity;

typedef struct Fn8020F998Lookup {
    u8 unknown_00[0x24];
    Fn8020F998Entity *entity;
} Fn8020F998Lookup;

typedef struct Fn8020F998Global {
    u8 unknown_00[8];
    s16 nextId;
} Fn8020F998Global;

extern Fn8020F998Global field_script_state;
extern Fn8020F998Entity *player_actor;
extern const f32 lbl_8034C2C4;

extern Fn8020F998Lookup *field_index_spawned_object(u32 identifier);
extern void *script_slot_object_post(Fn8020F998Record *record, u16 identifier);
extern Fn8020F998Object *arena_allocate_counted_list0(u32 count, u32 size);
extern void script_command_post_object(Fn8020F998Record *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        Fn8020F998Object *object);
extern void script_task_record_insert(Fn8020F998Record *record);

s32 script_object_queue_tag0a(u32 identifier, const Fn8020F998Vector *position,
                u32 field_28, u32 field_2C, u32 field_30, s32 amount)
{
    Fn8020F998Record record;
    Fn8020F998Record prerequisite;
    Fn8020F998Object *object;
    Fn8020F998Entity *entity;

    if ((u16)identifier == 0xFFFF) {
        entity = player_actor;
    } else {
        Fn8020F998Lookup *lookup = field_index_spawned_object(identifier);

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
    object = arena_allocate_counted_list0(1, sizeof(Fn8020F998Object));
    if (object == 0) {
        return 0;
    }

    record.object_30 = object;
    object->identifier = identifier;
    object->position.x = position->x;
    object->position.y = position->y;
    object->position.z = position->z;
    object->field_28 = field_28;
    object->field_2C = field_2C;
    object->field_30 = field_30;
    object->amount = (f32)amount / lbl_8034C2C4;
    object->state = 0;
    object->enabled = 1;
    script_command_post_object(&record, 6, object->identifier, 0xA,
                field_script_state.nextId, object);
    record.field_18 = 0x24;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
