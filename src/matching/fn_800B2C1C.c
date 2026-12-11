typedef unsigned char u8;
typedef unsigned int u32;

typedef struct RadialMeshTaskTask RadialMeshTaskTask;
typedef struct RadialMeshTaskOwner RadialMeshTaskOwner;
typedef struct RadialMeshTaskContainer RadialMeshTaskContainer;
typedef struct RadialMeshTaskSettings RadialMeshTaskSettings;
typedef struct RadialMeshTaskRecord RadialMeshTaskRecord;
typedef struct RadialMeshTaskResource RadialMeshTaskResource;
typedef struct RadialMeshTaskNode RadialMeshTaskNode;

struct RadialMeshTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[6];
    float value_20;
    RadialMeshTaskOwner *owner_24;
};

struct RadialMeshTaskSettings {
    u32 frame_00;
};

struct RadialMeshTaskContainer {
    u8 pad_00[0x10];
    RadialMeshTaskSettings *settings_10;
};

struct RadialMeshTaskRecord {
    u8 pad_000[0x1a0];
    u32 callback_1a0;
    u8 pad_1a4[0xbc];
    u32 callback_260;
    u8 pad_264[0xb8];
    u32 callback_31c;
};

struct RadialMeshTaskNode {
    u8 pad_00[0x7c];
    RadialMeshTaskNode *next_7c;
};

struct RadialMeshTaskResource {
    u8 pad_000[0x108];
    RadialMeshTaskNode *head_108;
    RadialMeshTaskNode *field_10c;
};

struct RadialMeshTaskOwner {
    u8 pad_000[0x8];
    u32 field_008;
    u8 pad_00c[0xc];
    u32 flags_018;
    u8 pad_01c[0x1ac];
    RadialMeshTaskContainer *container_1c8;
    u8 pad_1cc[0xc];
    RadialMeshTaskRecord *record_1d8;
    u8 pad_1dc[0x8c];
    RadialMeshTaskResource *resource_268;
    u8 field_26c;
};

extern const float lbl_80348F00;
extern void actor_script_state_create(RadialMeshTaskTask *task);
extern void script_actor_step(RadialMeshTaskOwner *owner);
extern void actor_script_state_free(RadialMeshTaskOwner *owner);
extern void *arena_allocate_counted_list0(u32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void route_task_release(RadialMeshTaskTask *task);
extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);
extern void radial_ring_mesh_build(RadialMeshTaskOwner *owner, RadialMeshTaskResource *resource);
extern void radial_mesh_step(RadialMeshTaskTask *task, RadialMeshTaskOwner *owner);

extern u32 event_flag_bits[];
extern void radial_mesh_state0(RadialMeshTaskTask *, RadialMeshTaskOwner *);

void radial_mesh_task(RadialMeshTaskTask *task) {
    RadialMeshTaskRecord *record;
    RadialMeshTaskNode *node;
    RadialMeshTaskResource *resource;
    int state;
    RadialMeshTaskOwner *owner;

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
    radial_mesh_state0(task, owner);
    task->value_20 = lbl_80348F00;

state_1:
    script_actor_step(owner);
    goto done;

state_2:
    record = owner->record_1d8;
    if ((event_flag_bits[0x13C / 4] & 0x200) != 0) {
        record->callback_1a0 = 1;
    } else {
        record->callback_1a0 = 0;
    }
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
            RadialMeshTaskNode *old_node = node;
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
