typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn800B2C1CTask Fn800B2C1CTask;
typedef struct Fn800B2C1COwner Fn800B2C1COwner;
typedef struct Fn800B2C1CContainer Fn800B2C1CContainer;
typedef struct Fn800B2C1CSettings Fn800B2C1CSettings;
typedef struct Fn800B2C1CRecord Fn800B2C1CRecord;
typedef struct Fn800B2C1CResource Fn800B2C1CResource;
typedef struct Fn800B2C1CNode Fn800B2C1CNode;

struct Fn800B2C1CTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[6];
    float value_20;
    Fn800B2C1COwner *owner_24;
};

struct Fn800B2C1CSettings {
    u32 frame_00;
};

struct Fn800B2C1CContainer {
    u8 pad_00[0x10];
    Fn800B2C1CSettings *settings_10;
};

struct Fn800B2C1CRecord {
    u8 pad_000[0x1a0];
    u32 callback_1a0;
    u8 pad_1a4[0xbc];
    u32 callback_260;
    u8 pad_264[0xb8];
    u32 callback_31c;
};

struct Fn800B2C1CNode {
    u8 pad_00[0x7c];
    Fn800B2C1CNode *next_7c;
};

struct Fn800B2C1CResource {
    u8 pad_000[0x108];
    Fn800B2C1CNode *head_108;
    Fn800B2C1CNode *field_10c;
};

struct Fn800B2C1COwner {
    u8 pad_000[0x8];
    u32 field_008;
    u8 pad_00c[0xc];
    u32 flags_018;
    u8 pad_01c[0x1ac];
    Fn800B2C1CContainer *container_1c8;
    u8 pad_1cc[0xc];
    Fn800B2C1CRecord *record_1d8;
    u8 pad_1dc[0x8c];
    Fn800B2C1CResource *resource_268;
    u8 field_26c;
};

extern const float lbl_80348F00;
extern void actor_script_state_create(Fn800B2C1CTask *task);
extern void script_actor_step(Fn800B2C1COwner *owner);
extern void actor_script_state_free(Fn800B2C1COwner *owner);
extern void *arena_allocate_counted_list0(u32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void route_task_release(Fn800B2C1CTask *task);
extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);
extern void radial_ring_mesh_build(Fn800B2C1COwner *owner, Fn800B2C1CResource *resource);
extern void radial_mesh_step(Fn800B2C1CTask *task, Fn800B2C1COwner *owner);

extern u32 event_flag_bits[];
extern void radial_mesh_state0(Fn800B2C1CTask *, Fn800B2C1COwner *);

void radial_mesh_task(Fn800B2C1CTask *task) {
    Fn800B2C1CRecord *record;
    Fn800B2C1CNode *node;
    Fn800B2C1CResource *resource;
    int state;
    Fn800B2C1COwner *owner;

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
            Fn800B2C1CNode *old_node = node;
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
