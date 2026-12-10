typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8020FC7CObject {
    u32 state;
    u8 unknown_04[0x14];
    u16 identifier;
    u16 field_1A;
    u32 field_1C;
    u32 field_20;
    f32 amount;
    u8 unknown_28[0x1C];
} Fn8020FC7CObject;

typedef struct Fn8020FC7CRecord {
    s32 active;
    u32 field_04;
    void *handle;
    Fn8020FC7CObject *object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    Fn8020FC7CObject *object_2C;
    Fn8020FC7CObject *object_30;
} Fn8020FC7CRecord;

typedef struct Fn8020FC7CEntityState {
    u32 field_00;
    u32 field_04;
    void *activeObject;
} Fn8020FC7CEntityState;

typedef struct Fn8020FC7CEntity {
    u8 unknown_000[0x1D8];
    Fn8020FC7CEntityState *state;
} Fn8020FC7CEntity;

typedef struct Fn8020FC7CLookup {
    u8 unknown_00[0x24];
    Fn8020FC7CEntity *entity;
} Fn8020FC7CLookup;

typedef struct Fn8020FC7CGlobal {
    u8 unknown_00[8];
    s16 nextId;
} Fn8020FC7CGlobal;

extern Fn8020FC7CGlobal field_script_state;
extern Fn8020FC7CEntity *player_actor;
extern const f32 lbl_8034C2C4;

extern Fn8020FC7CLookup *field_index_spawned_object(u32 identifier);
extern void *script_slot_object_post(Fn8020FC7CRecord *record, u16 identifier);
extern Fn8020FC7CObject *arena_allocate_counted_list0(u32 count, u32 size);
extern void script_command_post_object(Fn8020FC7CRecord *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        Fn8020FC7CObject *object);
extern void script_task_record_insert(Fn8020FC7CRecord *record);

s32 script_object_queue_tag12(u32 identifier, u32 field_1C, u32 field_20, s32 amount)
{
    Fn8020FC7CRecord record;
    Fn8020FC7CRecord prerequisite;
    Fn8020FC7CObject *object;
    Fn8020FC7CEntity *entity;

    if ((u16)identifier == 0xFFFF) {
        entity = player_actor;
    } else {
        Fn8020FC7CLookup *lookup = field_index_spawned_object(identifier);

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
    object = arena_allocate_counted_list0(1, sizeof(Fn8020FC7CObject));
    if (object == 0) {
        return 0;
    }

    record.object_30 = object;
    object->identifier = identifier;
    object->field_1C = field_1C;
    object->field_20 = field_20;
    object->amount = (f32)amount / lbl_8034C2C4;
    object->state = 0;
    script_command_post_object(&record, 6, object->identifier, 0x12,
                field_script_state.nextId, object);
    record.field_18 = 0x1C;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
