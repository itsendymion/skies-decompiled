typedef signed int s32;
typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct RibbonTrailTaskTask RibbonTrailTaskTask;
typedef struct RibbonTrailTaskOwner RibbonTrailTaskOwner;
typedef struct RibbonTrailTaskSettings RibbonTrailTaskSettings;
typedef struct RibbonTrailTaskManager RibbonTrailTaskManager;
typedef struct RibbonTrailTaskResource RibbonTrailTaskResource;
typedef struct RibbonTrailTaskInner RibbonTrailTaskInner;
typedef struct RibbonTrailTaskNode RibbonTrailTaskNode;

struct RibbonTrailTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a;
    u8 timer_1b;
    u8 pad_1c[0x04];
    f32 field_20;
    RibbonTrailTaskOwner *owner_24;
};

struct RibbonTrailTaskSettings {
    u32 kind_00;
    u8 pad_04[0x44];
    u32 mode_48;
    u8 pad_4c[0x44];
    u32 timer_90;
};

struct RibbonTrailTaskManager {
    u8 pad_00[0x10];
    RibbonTrailTaskSettings *settings_10;
};

struct RibbonTrailTaskInner {
    u8 pad_00[0x08];
    void *field_08;
};

struct RibbonTrailTaskResource {
    RibbonTrailTaskInner *inner_00;
};

struct RibbonTrailTaskData1D8 {
    u8 pad_000[0x1a0];
    u32 field_1a0;
    u8 pad_1a4[0xbc];
    void (*field_260)(void);
    u8 pad_264[0xb8];
    void (*field_31c)(void);
};

struct RibbonTrailTaskNode {
    u8 pad_00[0x58];
    RibbonTrailTaskNode *next_58;
};

struct RibbonTrailTaskOwner {
    u8 pad_000[0x18];
    u32 flags_18;
    u8 pad_1c[0xe4];
    RibbonTrailTaskResource *data_100;
    u8 pad_104[0x80];
    s32 field_184;
    u8 pad_188[0x40];
    RibbonTrailTaskManager *manager_1c8;
    u8 pad_1cc[0x0c];
    struct RibbonTrailTaskData1D8 *data_1d8;
    u8 pad_1dc[0x1e];
    s8 byte_1fa;
    s8 byte_1fb;
    s16 timer_1fc;
    u8 pad_200[0x0a];
    u16 value_208;
    u16 value_20a;
    u8 pad_20c[0x40];
    u8 pad_24c[0x10];
    RibbonTrailTaskNode *nodes_25c;
    void *data_260;
    void *data_264;
    u8 pad_268[0x04];
    u8 byte_26c;
    u8 pad_270[0x14];
};

extern void actor_script_state_create(RibbonTrailTaskTask *task);
extern s32 script_actor_step(RibbonTrailTaskOwner *owner);
extern s32 actor_poll_sync_record(RibbonTrailTaskOwner *owner);
extern void actor_script_state_free(RibbonTrailTaskOwner *owner);
extern void arena_free_list0(void *resource);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(RibbonTrailTaskTask *task);
extern void *object_texture_list(RibbonTrailTaskOwner *owner);
extern void texture_cache_register_list(void *resource);
extern void effect_attach_apply_if_fixed(RibbonTrailTaskOwner *owner);
extern void effect_attach_update(RibbonTrailTaskOwner *owner, void *resource);
extern void effect_object_resolve_placement(RibbonTrailTaskOwner *owner);
extern void ribbon_trail_advance(RibbonTrailTaskOwner *owner);
extern void ribbon_segment_texture_index(RibbonTrailTaskOwner *owner);
typedef struct RibbonTrailTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} RibbonTrailTaskVec3;
extern void render_matrix_transform_point(s32 mode, void *input, RibbonTrailTaskVec3 *output);
extern const f32 lbl_80348F38;
extern s32 main_mode_states[];
extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);

void ribbon_trail_task(RibbonTrailTaskTask *task) {
    RibbonTrailTaskOwner *owner;
    struct RibbonTrailTaskData1D8 *record_task;
    RibbonTrailTaskNode *node;
    s32 state;

    owner = task->owner_24;
    if ((task->flags_18 & 0x20) != 0) {
        task->state_19 = 0xff;
    }
    if (main_mode_states[6] == 0xf) {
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
    } else {
        if (state == 0xff) {
            goto state_cleanup;
        }
        if (state >= 0xff) {
            return;
        }
        return;
    }

state_0:
    task->timer_1b = 0xfa;
    owner->byte_26c = 1;
    if (owner->manager_1c8->settings_10->kind_00 < 0x27) {
        task->state_19 = 4;
        goto done;
    }
    actor_script_state_create(task);
    record_task = owner->data_1d8;
    if (record_task != 0) {
        *(u32 *)((u8 *)record_task + 0x1a0) = 0;
        *(void **)((u8 *)record_task + 0x260) = (void *)effect_callback0_empty;
        *(void **)((u8 *)record_task + 0x31c) = (void *)particle_emitter_callback13;
    }
    owner->data_100 = object_texture_list(owner);
    if (owner->data_100 != 0) {
        texture_cache_register_list(owner->data_100);
    }
    effect_attach_apply_if_fixed(owner);
    owner->data_100 = object_texture_list(owner);
    owner->flags_18 |= 0x1000;
    if (owner->manager_1c8->settings_10->mode_48 == 1) {
        task->owner_24->byte_1fa = 1;
        task->state_19 = 2;
    } else {
        task->owner_24->byte_1fb = 1;
        task->state_19 = 1;
    }
state_1:
    if (owner->byte_1fb == 1) {
        node = owner->nodes_25c;
        if (node != 0) {
            while (node != 0) {
                RibbonTrailTaskNode *old_node = node;
                node = node->next_58;
                if (old_node != 0) {
                    arena_free_list0(old_node);
                }
            }
            owner->nodes_25c = 0;
        }
        owner->byte_1fb = 0;
    }
    if (script_actor_step(owner) == 0) {
        goto done;
    }
    if (actor_poll_sync_record(owner) != 1) {
        goto done;
    }
    task->owner_24->byte_1fa = 1;
    task->state_19 = 2;

state_2:
    record_task = owner->data_1d8;
    effect_attach_update(owner, record_task);
    script_actor_step(owner);
    effect_object_resolve_placement(owner);
    if (owner->byte_1fa == 1) {
        owner->byte_1fa = 0;
        owner->byte_1fb = 0;
        owner->timer_1fc = owner->manager_1c8->settings_10->timer_90;
        if (owner->timer_1fc == 0) {
            owner->timer_1fc = -1;
        }
        owner->value_208 = 0;
        owner->value_20a = 0;
        node = owner->nodes_25c;
        if (node != 0) {
            while (node != 0) {
                RibbonTrailTaskNode *old_node = node;
                node = node->next_58;
                if (old_node != 0) {
                    arena_free_list0(old_node);
                }
            }
            owner->nodes_25c = 0;
        }
        goto done;
    }
    ribbon_trail_advance(owner);
    {
        RibbonTrailTaskVec3 value;
        render_matrix_transform_point(0, &owner->pad_24c, &value);
        task->field_20 = lbl_80348F38 + value.z;
        record_task = owner->data_1d8;
        if (record_task != 0) {
            state = record_task->field_1a0;
        } else {
            state = 1;
        }
        if (state != 0) {
            goto timer;
        }
    }
    if (owner->field_184 == 0) {
        ribbon_segment_texture_index(owner);
    }
timer:
    if (owner->timer_1fc > 0) {
        owner->timer_1fc--;
    } else if (owner->timer_1fc == 0) {
        task->owner_24->byte_1fb = 1;
        task->state_19 = 1;
    }
    goto done;

state_cleanup:
    actor_script_state_free(owner);
    node = owner->nodes_25c;
    if (node != 0) {
        while (node != 0) {
            RibbonTrailTaskNode *old_node = node;
            node = node->next_58;
            if (old_node != 0) {
                arena_free_list0(old_node);
            }
        }
        owner->nodes_25c = 0;
    }
    if (owner->data_100 != 0 && owner->data_100->inner_00->field_08 != 0) {
        texture_cache_release_list(owner->data_100, 0);
    }
    owner->data_264 = 0;
    owner->data_260 = 0;
    owner->nodes_25c = 0;
    route_task_release(task);
    goto done;
state_4:
    if (owner->manager_1c8->settings_10->kind_00 >= 0x27) {
        task->state_19 = 0;
    }
done:
    ;
}
