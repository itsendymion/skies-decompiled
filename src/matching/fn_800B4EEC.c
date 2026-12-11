typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct RadialMeshStepResource RadialMeshStepResource;
typedef struct RadialMeshStepContainer RadialMeshStepContainer;
typedef struct RadialMeshStepRecord RadialMeshStepRecord;
typedef struct RadialMeshStepOutput RadialMeshStepOutput;
typedef struct RadialMeshStepOwner RadialMeshStepOwner;
typedef struct RadialMeshStepTask RadialMeshStepTask;
typedef struct RadialMeshStepValues RadialMeshStepValues;

struct RadialMeshStepValues {
    u32 first;
    u32 second;
    u32 third;
};

struct RadialMeshStepResource {
    u8 pad_00[0x10];
    void *field_10;
    u8 pad_14[0x30];
    s32 field_44;
};

struct RadialMeshStepContainer {
    u8 pad_00[0x10];
    RadialMeshStepResource *resource_10;
};

struct RadialMeshStepOutput {
    u8 pad_00[0x4];
    RadialMeshStepValues values_04;
    RadialMeshStepValues values_10;
    u8 pad_1c[0x6f - 0x1c];
    s8 state_6f;
};

struct RadialMeshStepRecord {
    u8 pad_000[0x1c8];
    RadialMeshStepContainer *container_1c8;
    u8 pad_1cc[0xc];
    RadialMeshStepTask *task_1d8;
    u8 pad_1dc[0x1fa - 0x1dc];
    s8 pending_1fa;
    u8 pad_1fb[0x20c - 0x1fb];
    RadialMeshStepValues values_20c;
    u8 pad_218[0x24c - 0x218];
    RadialMeshStepValues values_24c;
    u8 pad_258[0x268 - 0x258];
    RadialMeshStepOutput *output_268;
};

struct RadialMeshStepOwner {
    u8 pad_00[0x19];
    u8 flag_19;
    u8 pad_1a[0xa];
    RadialMeshStepTask *task_24;
};

struct RadialMeshStepTask {
    u8 pad_000[0x1fb];
    u8 flag_1fb;
};

extern void effect_attach_update(RadialMeshStepRecord *record, RadialMeshStepTask *task);
extern void script_actor_step(RadialMeshStepRecord *record);
extern void effect_object_resolve_placement(RadialMeshStepRecord *record);
extern void radial_mesh_reset_nodes(RadialMeshStepRecord *record, RadialMeshStepOutput *output);
extern void radial_mesh_put_out_rings(RadialMeshStepRecord *record, RadialMeshStepOutput *output);
extern void radial_mesh_pulse_step(RadialMeshStepRecord *record, RadialMeshStepOutput *output);
extern void radial_mesh_light_rings(RadialMeshStepRecord *record, RadialMeshStepOutput *output);
extern void radial_mesh_draw_nodes(RadialMeshStepRecord *record, RadialMeshStepOutput *output);

void radial_mesh_step(RadialMeshStepOwner *owner, RadialMeshStepRecord *record) {
    RadialMeshStepContainer *container;
    RadialMeshStepTask *task;
    RadialMeshStepResource *resource;
    RadialMeshStepOutput *output;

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
