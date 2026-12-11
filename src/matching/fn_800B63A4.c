typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct TrailEffectTaskTask TrailEffectTaskTask;
typedef struct TrailEffectTaskOwner TrailEffectTaskOwner;
typedef struct TrailEffectTaskSettings TrailEffectTaskSettings;
typedef struct TrailEffectTaskContainer TrailEffectTaskContainer;
typedef struct TrailEffectTaskRecordTask TrailEffectTaskRecordTask;
typedef struct TrailEffectTaskNode TrailEffectTaskNode;
typedef struct TrailEffectTaskResource TrailEffectTaskResource;
typedef struct TrailEffectTaskResourceInner TrailEffectTaskResourceInner;

struct TrailEffectTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x20 - 0x1a];
    f32 value_20;
    TrailEffectTaskOwner *owner_24;
};

struct TrailEffectTaskSettings {
    u32 frame_00;
    u8 pad_04[0x48 - 0x04];
    u32 mode_48;
    u8 pad_4c[0xcc - 0x4c];
    u32 delay_cc;
};

struct TrailEffectTaskContainer {
    u8 pad_00[0x10];
    TrailEffectTaskSettings *settings_10;
};

struct TrailEffectTaskRecordTask {
    u8 pad_000[0x1a0];
    s32 ready_1a0;
};

struct TrailEffectTaskNode {
    u8 pad_00[0x58];
    TrailEffectTaskNode *next_58;
};

struct TrailEffectTaskResource {
    TrailEffectTaskResourceInner *inner_00;
};

struct TrailEffectTaskResourceInner {
    u8 pad_00[0x8];
    void *field_08;
};

struct TrailEffectTaskOwner {
    u8 pad_000[0x18];
    u32 flags_18;
    u8 pad_01c[0xe4];
    TrailEffectTaskResource *resource_100;
    u8 pad_104[0x80];
    s32 field_184;
    u8 pad_188[0x40];
    TrailEffectTaskContainer *container_1c8;
    u8 pad_1cc[0xc];
    TrailEffectTaskRecordTask *record_task_1d8;
    u8 pad_1dc[0x1e];
    s8 pending_1fa;
    s8 active_1fb;
    s16 delay_1fc;
    u8 pad_1fe[0x5e];
    TrailEffectTaskNode *nodes_25c;
    void *field_260;
    void *field_264;
    u8 pad_268[4];
    u8 field_26c;
};

typedef struct TrailEffectTaskGlobal {
    u8 pad_00[0x18];
    s32 state_18;
} TrailEffectTaskGlobal;

extern TrailEffectTaskGlobal main_mode_states;
extern f32 lbl_80348F48;

extern void actor_script_state_create(TrailEffectTaskTask *task);
extern s32 script_actor_step(TrailEffectTaskOwner *owner);
extern s32 actor_poll_sync_record(TrailEffectTaskOwner *owner);
extern void actor_script_state_free(TrailEffectTaskOwner *owner);
extern void arena_free_list0(void *resource);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void texture_cache_register_list(void *resource);
extern void route_task_release(TrailEffectTaskTask *task);
extern void effect_attach_update(TrailEffectTaskOwner *owner, TrailEffectTaskRecordTask *record_task);
extern void effect_object_resolve_placement(TrailEffectTaskOwner *owner);
extern void *object_texture_list(TrailEffectTaskOwner *owner);
extern void effect_attach_apply_if_fixed(TrailEffectTaskOwner *owner);
extern void trail_push_node(TrailEffectTaskOwner *owner);
extern void trail_effect_draw(TrailEffectTaskOwner *owner);
extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);

void trail_effect_task(TrailEffectTaskTask *task) {
    TrailEffectTaskOwner *owner;
    TrailEffectTaskRecordTask *record_task;
    TrailEffectTaskNode *node;
    s32 state;
    u32 flags_18;
    f32 value_20;
    s16 delay_1fc;

    owner = task->owner_24;
    if ((task->flags_18 & 0x20) != 0) {
        task->state_19 = 0xff;
    }
    if (main_mode_states.state_18 == 0xf) {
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
    else {
        if (state == 0xff) {
            goto state_cleanup;
        }
        if (state >= 0xff) {
            return;
        }
        return;
    }

state_0:
    task->pad_1a[1] = 0xfa;
    owner->field_26c = 1;
    if (owner->container_1c8->settings_10->frame_00 < 0x3e) {
        task->state_19 = 4;
        goto done;
    }
    actor_script_state_create(task);
    record_task = owner->record_task_1d8;
    if (record_task != 0) {
        *(u32 *)((u8 *)record_task + 0x1a0) = 0;
        *(void **)((u8 *)record_task + 0x260) = (void *)effect_callback0_empty;
        *(void **)((u8 *)record_task + 0x31c) = (void *)particle_emitter_callback13;
    }
    owner->resource_100 = (TrailEffectTaskResource *)object_texture_list(owner);
    if (owner->resource_100 != 0) {
        texture_cache_register_list(owner->resource_100);
    }
    effect_attach_apply_if_fixed(owner);
    flags_18 = owner->flags_18;
    value_20 = lbl_80348F48;
    owner->flags_18 = flags_18 | 0x1000;
    task->value_20 = value_20;
    if (owner->container_1c8->settings_10->mode_48 == 1) {
        task->owner_24->pending_1fa = 1;
        task->state_19 = 2;
    } else {
        task->owner_24->active_1fb = 1;
        task->state_19 = 1;
    }
state_1:
    if (owner->active_1fb != 0) {
        node = owner->nodes_25c;
        if (node != 0) {
            while (node != 0) {
                TrailEffectTaskNode *old_node = node;
                node = node->next_58;
                if (old_node != 0) {
                    arena_free_list0(old_node);
                }
            }
            owner->nodes_25c = 0;
        }
        owner->active_1fb = 0;
    }
    if (script_actor_step(owner) == 0) {
        goto done;
    }
    if (actor_poll_sync_record(owner) != 1) {
        goto done;
    }
    task->owner_24->pending_1fa = 1;
    task->state_19 = 2;

state_2:
    record_task = owner->record_task_1d8;
    effect_attach_update(owner, record_task);
    script_actor_step(owner);
    effect_object_resolve_placement(owner);
    if (owner->pending_1fa == 1) {
        owner->pending_1fa = 0;
        owner->active_1fb = 0;
        owner->delay_1fc = (s16)owner->container_1c8->settings_10->delay_cc;
        if (owner->delay_1fc == 0) {
            owner->delay_1fc = -1;
        }
        *(s16 *)((u8 *)owner + 0x208) = 0;
        *(s16 *)((u8 *)owner + 0x20a) = 0;
        node = owner->nodes_25c;
        if (node != 0) {
            while (node != 0) {
                TrailEffectTaskNode *old_node = node;
                node = node->next_58;
                if (old_node != 0) {
                    arena_free_list0(old_node);
                }
            }
            owner->nodes_25c = 0;
        }
        goto done;
    }
    trail_push_node(owner);
    record_task = owner->record_task_1d8;
    if (record_task != 0) {
        state = record_task->ready_1a0;
    } else {
        state = 1;
    }
    if (state == 0 && owner->field_184 == 0) {
        trail_effect_draw(owner);
    }
    delay_1fc = owner->delay_1fc;
    if (delay_1fc > 0) {
        owner->delay_1fc = (s16)(delay_1fc - 1);
        goto done;
    }
    if (delay_1fc == 0) {
        task->owner_24->active_1fb = 1;
        task->state_19 = 1;
        goto done;
    }
    if (-(delay_1fc + 1) <= (s16)owner->container_1c8->settings_10->delay_cc) {
        owner->delay_1fc = (s16)(delay_1fc - 1);
    }
    goto done;

state_cleanup:
    actor_script_state_free(owner);
    if (owner->resource_100 != 0 && owner->resource_100->inner_00->field_08 != 0) {
        texture_cache_release_list(owner->resource_100, 0);
    }
    node = owner->nodes_25c;
    if (node != 0) {
        while (node != 0) {
            TrailEffectTaskNode *old_node = node;
            node = node->next_58;
            if (old_node != 0) {
                arena_free_list0(old_node);
            }
        }
        owner->nodes_25c = 0;
    }
    owner->field_264 = 0;
    owner->field_260 = 0;
    owner->nodes_25c = 0;
    route_task_release(task);
    goto done;

state_4:
    if (owner->container_1c8->settings_10->frame_00 >= 0x3e) {
        task->state_19 = 0;
    }
done:
    ;
}
