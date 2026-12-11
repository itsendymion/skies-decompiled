typedef unsigned char u8;
typedef unsigned int u32;

typedef struct RadialMeshState0Task RadialMeshState0Task;
typedef struct RadialMeshState0Owner RadialMeshState0Owner;
typedef struct RadialMeshState0Clock RadialMeshState0Clock;
typedef struct RadialMeshState0ClockHolder RadialMeshState0ClockHolder;
typedef struct RadialMeshState0Sub RadialMeshState0Sub;
typedef struct Fn800B2B34Record Fn800B2B34Record;

struct RadialMeshState0Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a;
    u8 timer_1b;
    u8 pad_1c[0x24 - 0x1c];
    RadialMeshState0Owner *owner_24;
};

struct RadialMeshState0Clock {
    u32 frame_00;
};

struct RadialMeshState0ClockHolder {
    u8 pad_00[0x10];
    RadialMeshState0Clock *clock_10;
};

struct RadialMeshState0Sub {
    u8 pad_000[0x1a0];
    u32 field_1a0;
};

struct RadialMeshState0Owner {
    u32 field_000;
    u8 pad_004[0x08 - 0x04];
    u32 field_008;
    u8 pad_00c[0x18 - 0x0c];
    u32 flags_018;
    u8 pad_01c[0x1c8 - 0x1c];
    RadialMeshState0ClockHolder *clock_holder_1c8;
    u8 pad_1cc[0x1d8 - 0x1cc];
    RadialMeshState0Sub *sub_1d8;
    u8 pad_1dc[0x1fa - 0x1dc];
    u8 byte_1fa;
    u8 pad_1fb[0x25c - 0x1fb];
    void *data_25c;
    u8 pad_260[0x268 - 0x260];
    Fn800B2B34Record *record_268;
    u8 byte_26c;
};

extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);
extern void radial_ring_mesh_build(RadialMeshState0Owner *owner, Fn800B2B34Record *record);
extern void actor_script_state_create(RadialMeshState0Task *task);
extern void script_handler_install(RadialMeshState0Owner *owner, int route, void *callback);
extern Fn800B2B34Record *arena_allocate_counted_list0(int heap, u32 size);

void radial_mesh_state0(RadialMeshState0Task *task, RadialMeshState0Owner *owner) {
    if (owner->clock_holder_1c8->clock_10->frame_00 < 0x33) {
        task->state_19 = 4;
        return;
    }

    task->timer_1b = 0xFA;
    owner->byte_26c = 1;
    actor_script_state_create(task);
    script_handler_install(owner, 0, effect_callback0_empty);
    script_handler_install(owner, 13, particle_emitter_callback13);
    if (owner->sub_1d8 != 0) {
        owner->sub_1d8->field_1a0 = 0;
    }
    owner->record_268 = arena_allocate_counted_list0(1, 0x114);
    owner->flags_018 |= 0x1800;
    owner->field_008 = 1;
    radial_ring_mesh_build(owner, owner->record_268);
    task->owner_24->byte_1fa = 1;
    task->state_19 = 2;
}
