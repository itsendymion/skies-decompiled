typedef unsigned char u8;
typedef unsigned int u32;

typedef struct RadialMeshTaskTwinTask RadialMeshTaskTwinTask;
typedef struct RadialMeshTaskTwinOwner RadialMeshTaskTwinOwner;
typedef struct RadialMeshTaskTwinContainer RadialMeshTaskTwinContainer;
typedef struct RadialMeshTaskTwinSettings RadialMeshTaskTwinSettings;
typedef struct RadialMeshTaskTwinRecord RadialMeshTaskTwinRecord;
typedef struct RadialMeshTaskTwinResource RadialMeshTaskTwinResource;
typedef struct RadialMeshTaskTwinNode RadialMeshTaskTwinNode;

struct RadialMeshTaskTwinTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[6];
    float value_20;
    RadialMeshTaskTwinOwner *owner_24;
};

struct RadialMeshTaskTwinSettings {
    u32 frame_00;
};

struct RadialMeshTaskTwinContainer {
    u8 pad_00[0x10];
    RadialMeshTaskTwinSettings *settings_10;
};

struct RadialMeshTaskTwinRecord {
    u8 pad_000[0x1a0];
    u32 callback_1a0;
    u8 pad_1a4[0xbc];
    u32 callback_260;
    u8 pad_264[0xb8];
    u32 callback_31c;
};

struct RadialMeshTaskTwinNode {
    u8 pad_00[0x7c];
    RadialMeshTaskTwinNode *next_7c;
};

struct RadialMeshTaskTwinResource {
    u8 pad_000[0x108];
    RadialMeshTaskTwinNode *head_108;
    RadialMeshTaskTwinNode *field_10c;
};

struct RadialMeshTaskTwinOwner {
    u8 pad_000[0x8];
    u32 field_008;
    u8 pad_00c[0xc];
    u32 flags_018;
    u8 pad_01c[0x1ac];
    RadialMeshTaskTwinContainer *container_1c8;
    u8 pad_1cc[0xc];
    RadialMeshTaskTwinRecord *record_1d8;
    u8 pad_1dc[0x8c];
    RadialMeshTaskTwinResource *resource_268;
    u8 field_26c;
};

extern const float lbl_80348F38;
extern void actor_script_state_create(RadialMeshTaskTwinTask *task);
extern void script_actor_step(RadialMeshTaskTwinOwner *owner);
extern void actor_script_state_free(RadialMeshTaskTwinOwner *owner);
extern void *arena_allocate_counted_list0(u32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void route_task_release(RadialMeshTaskTwinTask *task);
extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);
extern void radial_ring_mesh_build(RadialMeshTaskTwinOwner *owner, RadialMeshTaskTwinResource *resource);
extern void radial_mesh_step(RadialMeshTaskTwinTask *task, RadialMeshTaskTwinOwner *owner);

void radial_mesh_task_twin(RadialMeshTaskTwinTask *task) {
    RadialMeshTaskTwinOwner *owner;
    RadialMeshTaskTwinRecord *record;
    RadialMeshTaskTwinNode *node;
    RadialMeshTaskTwinResource *resource;
    int state;

    owner = task->owner_24;
    if ((task->flags_18 & 0x20) != 0) {
        task->state_19 = 0xff;
    }

    state = task->state_19;
    if (state == 4) {
        goto state_4;
    }
    if (state < 4) {
        if (state == 1) {
            goto state_1;
        }
        if (state >= 1) {
            goto state_2_dispatch;
        }
        if (state >= 0) {
            goto state_0;
        }
        goto done;
    state_2_dispatch:
        if (state >= 3) {
            goto state_cleanup;
        }
        goto state_2;
    }
    if (state == 0xff) {
        goto state_cleanup;
    }
    if (state >= 0xff) {
        return;
    }
    return;

state_0:
    task->pad_1a[1] = 0xfa;
    owner->field_26c = 1;
    actor_script_state_create(task);
    record = owner->record_1d8;
    if (record != 0) {
        record->callback_1a0 = 0;
        record->callback_260 = (u32)effect_callback0_empty;
        record->callback_31c = (u32)particle_emitter_callback13;
    }
    owner->resource_268 = (RadialMeshTaskTwinResource *)arena_allocate_counted_list0(1, 0x114);
    owner->flags_018 |= 0x1800;
    owner->field_008 = 0;
    radial_ring_mesh_build(owner, owner->resource_268);
    task->state_19 = 1;
    task->value_20 = lbl_80348F38;

state_1:
    script_actor_step(owner);
    goto done;

state_2:
    radial_mesh_step(task, owner);
    goto done;

state_cleanup:
    actor_script_state_free(owner);
    resource = owner->resource_268;
    if (resource != 0) {
        node = resource->head_108;
        if (node != 0) {
            goto node_loop_check;
        } else {
            goto resource_release;
        }
    node_loop_body:
        {
            RadialMeshTaskTwinNode *old_node = node;
            node = node->next_7c;
            if (old_node != 0) {
                arena_free_list0(old_node);
            }
        }
    node_loop_check:
        if (node != 0) {
            goto node_loop_body;
        }
        resource->field_10c = 0;
        resource->head_108 = 0;
    resource_release:
        resource = owner->resource_268;
        if (resource != 0) {
            arena_free_list0(resource);
            owner->resource_268 = 0;
        }
    }
resource_cleanup_done:
    route_task_release(task);
    goto done;

state_4:
    if (owner->container_1c8->settings_10->frame_00 >= 0x33) {
        task->state_19 = 0;
    }
done:
    ;
}
