typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn800B4EECResource Fn800B4EECResource;
typedef struct Fn800B4EECContainer Fn800B4EECContainer;
typedef struct Fn800B4EECRecord Fn800B4EECRecord;
typedef struct Fn800B4EECOutput Fn800B4EECOutput;
typedef struct Fn800B4EECOwner Fn800B4EECOwner;
typedef struct Fn800B4EECTask Fn800B4EECTask;
typedef struct Fn800B4EECValues Fn800B4EECValues;

struct Fn800B4EECValues {
    u32 first;
    u32 second;
    u32 third;
};

struct Fn800B4EECResource {
    u8 pad_00[0x10];
    void *field_10;
    u8 pad_14[0x30];
    s32 field_44;
};

struct Fn800B4EECContainer {
    u8 pad_00[0x10];
    Fn800B4EECResource *resource_10;
};

struct Fn800B4EECOutput {
    u8 pad_00[0x4];
    Fn800B4EECValues values_04;
    Fn800B4EECValues values_10;
    u8 pad_1c[0x6f - 0x1c];
    s8 state_6f;
};

struct Fn800B4EECRecord {
    u8 pad_000[0x1c8];
    Fn800B4EECContainer *container_1c8;
    u8 pad_1cc[0xc];
    Fn800B4EECTask *task_1d8;
    u8 pad_1dc[0x1fa - 0x1dc];
    s8 pending_1fa;
    u8 pad_1fb[0x20c - 0x1fb];
    Fn800B4EECValues values_20c;
    u8 pad_218[0x24c - 0x218];
    Fn800B4EECValues values_24c;
    u8 pad_258[0x268 - 0x258];
    Fn800B4EECOutput *output_268;
};

struct Fn800B4EECOwner {
    u8 pad_00[0x19];
    u8 flag_19;
    u8 pad_1a[0xa];
    Fn800B4EECTask *task_24;
};

struct Fn800B4EECTask {
    u8 pad_000[0x1fb];
    u8 flag_1fb;
};

extern void effect_attach_update(Fn800B4EECRecord *record, Fn800B4EECTask *task);
extern void script_actor_step(Fn800B4EECRecord *record);
extern void effect_object_resolve_placement(Fn800B4EECRecord *record);
extern void radial_mesh_reset_nodes(Fn800B4EECRecord *record, Fn800B4EECOutput *output);
extern void radial_mesh_put_out_rings(Fn800B4EECRecord *record, Fn800B4EECOutput *output);
extern void radial_mesh_pulse_step(Fn800B4EECRecord *record, Fn800B4EECOutput *output);
extern void radial_mesh_light_rings(Fn800B4EECRecord *record, Fn800B4EECOutput *output);
extern void radial_mesh_draw_nodes(Fn800B4EECRecord *record, Fn800B4EECOutput *output);

void radial_mesh_step(Fn800B4EECOwner *owner, Fn800B4EECRecord *record) {
    Fn800B4EECContainer *container;
    Fn800B4EECTask *task;
    Fn800B4EECResource *resource;
    Fn800B4EECOutput *output;

    container = record->container_1c8;
    task = record->task_1d8;
    resource = container->resource_10;
    output = record->output_268;

    if (record->pending_1fa != 0) {
        effect_attach_update(record, task);
    }
    script_actor_step(record);
    effect_object_resolve_placement(record);

    if (record->pending_1fa != 0) {
        radial_mesh_reset_nodes(record, output);
        record->pending_1fa = 0;
    } else if (resource->field_44 <= 0) {
        output->values_04 = record->values_24c;
        output->values_10 = record->values_20c;
    }

    switch (output->state_6f) {
    case 0:
        radial_mesh_put_out_rings(record, output);
        break;
    case 1:
        radial_mesh_pulse_step(record, output);
        break;
    case 2:
        radial_mesh_light_rings(record, output);
        break;
    default:
        break;
    }

    if (output->state_6f == 3) {
        if (resource->field_10 != 0) {
            radial_mesh_reset_nodes(record, output);
        } else {
            owner->task_24->flag_1fb = 1;
            owner->flag_19 = 1;
        }
    } else {
        radial_mesh_draw_nodes(record, output);
    }
}
