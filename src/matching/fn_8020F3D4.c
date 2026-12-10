typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct VaList {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start(arguments, format) \
    ((void)format, __builtin_va_info(&arguments))

typedef struct Fn8020F3D4Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn8020F3D4Vector;

typedef struct Fn8020F3D4PathRecord {
    f32 x;
    f32 y;
    f32 z;
    u8 unused_0C[12];
    f32 speed;
    u32 word_1C;
    u32 word_20;
    f32 value_24;
    u32 word_28;
    u32 word_2C;
} Fn8020F3D4PathRecord;

typedef struct Fn8020F3D4Object {
    u32 state;
    u8 unknown_04[0x10];
    u32 active;
    u16 identifier;
    u16 unknown_1A;
    u32 count;
    Fn8020F3D4PathRecord *records;
    void *interpolator;
    u8 unknown_28[0x1C];
} Fn8020F3D4Object;

typedef struct Fn8020F3D4Record {
    s32 active;
    u32 field_04;
    void *handle;
    Fn8020F3D4Object *object_0C;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 taggedId;
    Fn8020F3D4Object *object_2C;
    Fn8020F3D4Object *object_30;
} Fn8020F3D4Record;

typedef struct Fn8020F3D4Positioned {
    u8 unknown_00[0x38];
    Fn8020F3D4Vector position;
} Fn8020F3D4Positioned;

typedef struct Fn8020F3D4EntityState {
    u8 unknown_00[8];
    void *activeObject;
} Fn8020F3D4EntityState;

typedef struct Fn8020F3D4Entity {
    u8 unknown_000[0x1D8];
    Fn8020F3D4EntityState *state;
} Fn8020F3D4Entity;

typedef struct Fn8020F3D4Lookup {
    u8 unknown_00[0x24];
    Fn8020F3D4Entity *entity;
} Fn8020F3D4Lookup;

typedef struct Fn8020F3D4Global {
    u8 unknown_00[8];
    s16 nextId;
} Fn8020F3D4Global;

extern Fn8020F3D4Global field_script_state;
extern Fn8020F3D4Entity *player_actor;

extern Fn8020F3D4Lookup *field_index_spawned_object(u32 identifier);
extern void *script_slot_object_post(Fn8020F3D4Record *record, u16 identifier);
extern Fn8020F3D4Object *arena_allocate_counted_list0(u32 count, u32 size);
extern void arena_free_list0(void *object);
extern void script_command_post_object(Fn8020F3D4Record *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        Fn8020F3D4Object *object);
extern void script_task_record_insert(Fn8020F3D4Record *record);
extern void script_path_snap_ground(s32 count, Fn8020F3D4PathRecord *records,
                        void *entity);
extern void *spline_path_build_twin(s32 count, Fn8020F3D4PathRecord *records,
                         Fn8020F3D4Vector *initial);
extern void *__va_arg(struct VaList *arguments, int type);

s32 script_object_queue_path_follow(u32 identifier, s32 count,
                Fn8020F3D4PathRecord *first, ...)
{
    VaList arguments;
    Fn8020F3D4Record record;
    Fn8020F3D4Record prerequisite;
    Fn8020F3D4Object *object;
    Fn8020F3D4Entity *entity;
    Fn8020F3D4Positioned *base;
    Fn8020F3D4PathRecord *records;
    void *interpolator;
    f32 saved_x;
    f32 saved_y;
    f32 saved_z;
    s32 record_index;

    if (count == 0) {
        return 0;
    }

    if ((u16)identifier == 0xFFFF) {
        entity = player_actor;
    } else {
        Fn8020F3D4Lookup *lookup = field_index_spawned_object(identifier);

        if (lookup == 0) {
            goto create_object;
        }
        entity = lookup->entity;
    }

    if (entity != 0 && entity->state->activeObject == 0) {
        if (script_slot_object_post(&prerequisite, (u16)identifier) != 0) {
            prerequisite.field_18 = 0x1A;
            prerequisite.active = 1;
            prerequisite.field_1C = 0;
            prerequisite.field_10 = 0;
            script_task_record_insert(&prerequisite);
        }
    }

create_object:
    object = arena_allocate_counted_list0(1, sizeof(Fn8020F3D4Object));
    if (object == 0) {
        return 0;
    }

    record.object_30 = object;
    object->identifier = (u16)identifier;
    object->state = 0;
    object->count = count;
    records = (Fn8020F3D4PathRecord *)arena_allocate_counted_list0(
        1, count * sizeof(Fn8020F3D4PathRecord));
    if (records == 0) {
        if (object != 0) {
            arena_free_list0(object);
        }
        return 0;
    }

    object->records = records;
    object->records[0] = *first;
    va_start(arguments, first);
    for (record_index = 1; record_index < count; record_index++) {
        Fn8020F3D4PathRecord *source;

        source = *(Fn8020F3D4PathRecord **)__va_arg(arguments, 1);
        records = (Fn8020F3D4PathRecord *)((u8 *)object->records + record_index * 0x30);
        *records = *source;
    }

    if (object->identifier == 0xFFFF) {
        entity = player_actor;
    } else {
        Fn8020F3D4Lookup *lookup = field_index_spawned_object(object->identifier);

        if (lookup == 0) {
            return 0;
        }
        entity = lookup->entity;
    }
    if (entity == 0) {
        return 0;
    }

    if (entity->state != 0) {
        f32 *values;

        base = (Fn8020F3D4Positioned *)entity->state->activeObject;
        if (base == 0) {
            base = (Fn8020F3D4Positioned *)entity;
        }
        saved_x = base->position.x;
        saved_y = base->position.y;
        saved_z = base->position.z;
        values = (f32 *)arena_allocate_counted_list0(1, object->count * sizeof(f32));
        {
            u32 i;

            for (i = 0; i < object->count; i++) {
                values[i] = object->records[i].y;
            }
        }
        script_path_snap_ground(object->count, object->records, base);
        interpolator = spline_path_build_twin(object->count, object->records,
                                   &base->position);
        object->interpolator = interpolator;
        if (interpolator == 0) {
            return 0;
        }
        for (record_index = 0; record_index < object->count; record_index++) {
            object->records[record_index].y = values[record_index];
        }
        if (values != 0) {
            arena_free_list0(values);
        }
        base->position.x = saved_x;
        base->position.y = saved_y;
        base->position.z = saved_z;
    }

    object->active = 1;
    script_command_post_object(&record, 6, object->identifier, 6,
                field_script_state.nextId, object);
    record.field_18 = 0x23;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    return 1;
}
