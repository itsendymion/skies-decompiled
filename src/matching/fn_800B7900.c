typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Task Task;
typedef struct Owner Owner;
typedef struct Settings Settings;
typedef struct Container Container;
typedef struct RecordTask RecordTask;
typedef struct Node Node;
typedef struct Resource Resource;
typedef struct ResourceInner ResourceInner;
typedef struct Vec3 Vec3;

struct Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x20 - 0x1a];
    f32 value_20;
    Owner *owner_24;
};

struct Settings {
    u32 frame_00;
    u8 pad_04[0x10 - 0x04];
    s32 value_10;
    u8 pad_14[0x48 - 0x14];
    u32 mode_48;
    u8 pad_4c[0x94 - 0x4c];
    f32 spread_94;
    u8 pad_98[0xa4 - 0x98];
    u32 timer_min_a4;
    u32 timer_max_a8;
    u32 interval_ac;
    u32 pad_b0;
    u32 delay_b4;
};

struct Container {
    u8 pad_00[0x10];
    Settings *settings_10;
};

struct RecordTask {
    u8 pad_000[0x1a0];
    s32 ready_1a0;
};

struct Node {
    u8 pad_00[0x10];
    Node *next_10;
};

struct Resource { ResourceInner *inner_00; };
struct ResourceInner { u8 pad_00[0x8]; void *field_08; };
struct Vec3 { f32 x, y, z; };

struct Owner {
    u8 pad_000[0x18];
    u32 flags_18;
    u8 pad_01c[0xe4];
    Resource *resource_100;
    u8 pad_104[0x80];
    s32 field_184;
    u8 pad_188[0x40];
    Container *container_1c8;
    u8 pad_1cc[0xc];
    RecordTask *record_task_1d8;
    u8 pad_1dc[0x1e];
    s8 pending_1fa;
    s8 active_1fb;
    s16 delay_1fc;
    u8 pad_1fe[0x22c - 0x1fe];
    u16 field_22c;
    u16 timer_22e;
    u16 interval_230;
    u8 pad_232[0x24c - 0x232];
    Vec3 position_24c;
    u8 pad_258[4];
    Node *nodes_25c;
    void *field_260;
    void *field_264;
    u8 pad_268[4];
    u8 field_26c;
};

typedef struct Global { u8 pad_00[0x18]; s32 state_18; } Global;

extern Global main_mode_states;
extern f32 lbl_80348E88;
extern f32 lbl_80348F1C;
extern f32 lbl_80348F28;
extern f32 lbl_80348F5C;
extern f32 lbl_80348F68;

extern void actor_script_state_create(Task *task);
extern s32 script_actor_step(Owner *owner);
extern s32 actor_poll_sync_record(Owner *owner);
extern void actor_script_state_free(Owner *owner);
extern void arena_free_list0(void *node);
extern void texture_cache_release_list(Resource *resource, s32 mode);
extern void texture_cache_register_list(Resource *resource);
extern void route_task_release(Task *task);
extern void effect_attach_update(Owner *owner, RecordTask *record_task);
extern void effect_object_resolve_placement(Owner *owner);
extern void *object_texture_list(Owner *owner);
extern void effect_attach_apply_if_fixed(Owner *owner);
extern void trail_layout_arc(Owner *owner);
extern void route_ribbon_draw(Owner *owner);
extern void arc_effect_nodes_rebuild(Owner *owner);
extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);
extern s32 game_rand(void);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(void *matrix, Vec3 *input, Vec3 *output);

static inline u16 random_timer(Settings *settings) {
    f32 random;
    f32 range;
    f32 value;

    random = lbl_80348F1C * (f32)game_rand();
    range = (f32)settings->timer_max_a8;
    value = (f32)settings->timer_min_a4;
    return (u16)(range * random + value);
}

void arc_effect_task(Task *task) {
    Owner *owner = task->owner_24;
    RecordTask *record_task;
    Node *node;
    Settings *settings;
    s32 state;
    s16 delay;
    s32 value;
    f32 spread;
    f32 task_value;

    if ((task->flags_18 & 0x20) != 0) task->state_19 = 0xff;
    if (main_mode_states.state_18 == 0xf) task->state_19 = 0xff;

    state = task->state_19;
    if (state == 4) goto state_4;
    if (state < 4) {
        if (state == 1) goto state_1;
        if (state >= 1) goto state_2_dispatch;
        if (state >= 0) goto state_0;
        goto done;
state_2_dispatch:
        if (state >= 3) goto state_cleanup;
        goto state_2;
    } else {
        if (state == 0xff) goto state_cleanup;
        if (state >= 0xff) return;
        return;
    }

state_0:
    task->pad_1a[1] = 0xfa;
    owner->field_26c = 1;
    if (owner->container_1c8->settings_10->frame_00 < 0x33) {
        task->state_19 = 4;
        goto done;
    }
    owner->pending_1fa = 0;
    owner->active_1fb = 0;
    owner->timer_22e = 0;
    owner->field_22c = 0;
    settings = owner->container_1c8->settings_10;
    owner->interval_230 = random_timer(settings);
    owner->delay_1fc = (s16)owner->container_1c8->settings_10->delay_b4;
    if (owner->delay_1fc == 0) owner->delay_1fc = -1;
    owner->resource_100 = (Resource *)object_texture_list(owner);
    if (owner->resource_100 != 0) texture_cache_register_list(owner->resource_100);
    actor_script_state_create(task);
    record_task = owner->record_task_1d8;
    if (record_task != 0) {
        record_task->ready_1a0 = 0;
        *(void **)((u8 *)record_task + 0x260) = (void *)effect_callback0_empty;
        *(void **)((u8 *)record_task + 0x31c) = (void *)particle_emitter_callback13;
    }
    effect_attach_apply_if_fixed(owner);
    value = (s32)owner->container_1c8->settings_10->frame_00 > 3
                ? owner->container_1c8->settings_10->value_10 : 0;
    if (value > 0) task_value = (f32)-value;
    else task_value = lbl_80348F68;
    task->value_20 = task_value;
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
        while (node != 0) {
            Node *old_node = node;
            node = node->next_10;
            if (old_node != 0) arena_free_list0(old_node);
        }
        owner->nodes_25c = 0;
        owner->field_22c = 0;
        owner->active_1fb = 0;
    }
    if (script_actor_step(owner) == 0) goto done;
    if (actor_poll_sync_record(owner) != 1) goto done;
    task->owner_24->pending_1fa = 1;
    task->state_19 = 2;

state_2:
    record_task = owner->record_task_1d8;
    effect_attach_update(owner, record_task);
    if (script_actor_step(owner) != 0 && actor_poll_sync_record(owner) == 2) {
        task->owner_24->active_1fb = 1;
        task->state_19 = 1;
        goto done;
    }
    effect_object_resolve_placement(owner);
    if (owner->pending_1fa != 0) {
        owner->pending_1fa = 0;
        owner->active_1fb = 0;
        owner->timer_22e = 0;
        owner->field_22c = 0;
        settings = owner->container_1c8->settings_10;
        owner->interval_230 = random_timer(settings);
        owner->delay_1fc = (s16)owner->container_1c8->settings_10->delay_b4;
        if (owner->delay_1fc == 0) owner->delay_1fc = -1;
        arc_effect_nodes_rebuild(owner);
        owner->pending_1fa = 0;
    }

    settings = owner->container_1c8->settings_10;
    spread = settings->spread_94;
    if (spread == lbl_80348E88) {
        f32 matrix[16];
        Vec3 angles;
        Vec3 delta;
        s32 x, y;
        render_matrix_set_identity(matrix);
        angles.y = lbl_80348E88;
        angles.x = lbl_80348E88;
        angles.z = spread;
        x = (s32)(lbl_80348F28 * (lbl_80348F5C *
                    (lbl_80348F1C * (f32)game_rand())));
        y = (s32)(lbl_80348F28 * (lbl_80348F5C *
                    (lbl_80348F1C * (f32)game_rand())));
        render_matrix_rotate_zyx(matrix, x, y, 0);
        render_matrix_transform_point(matrix, &angles, &delta);
        owner->position_24c.x += delta.x;
        owner->position_24c.y += delta.y;
        owner->position_24c.z += delta.z;
    }
    if (owner->timer_22e == 0) {
        record_task = owner->record_task_1d8;
        state = record_task != 0 ? record_task->ready_1a0 : 1;
        if (state == 0 && owner->field_184 == 0) {
            trail_layout_arc(owner);
            route_ribbon_draw(owner);
        }
    } else {
        owner->timer_22e--;
    }
    if (owner->container_1c8->settings_10->interval_ac != 0) {
        owner->interval_230--;
        if (owner->interval_230 == 0) {
            owner->timer_22e = (u16)(owner->container_1c8->settings_10->interval_ac *
                (lbl_80348F1C * (f32)game_rand()));
            if (owner->timer_22e == 0) owner->timer_22e = 1;
            settings = owner->container_1c8->settings_10;
            owner->interval_230 = random_timer(settings);
        }
    }
    delay = owner->delay_1fc;
    if (delay > 0) {
        owner->delay_1fc = (s16)(delay - 1);
        goto done;
    }
    if (delay == 0) {
        task->owner_24->active_1fb = 1;
        task->state_19 = 1;
        goto done;
    }
    goto done;

state_cleanup:
    node = owner->nodes_25c;
    while (node != 0) {
        Node *old_node = node;
        node = node->next_10;
        if (old_node != 0) arena_free_list0(old_node);
    }
    owner->nodes_25c = 0;
    owner->field_22c = 0;
    if (owner->resource_100 != 0 && owner->resource_100->inner_00->field_08 != 0)
        texture_cache_release_list(owner->resource_100, 0);
    actor_script_state_free(owner);
    owner->field_264 = 0;
    owner->field_260 = 0;
    owner->nodes_25c = 0;
    route_task_release(task);
    goto done;

state_4:
    if (owner->container_1c8->settings_10->frame_00 >= 0x33)
        task->state_19 = 0;
done:
    ;
}

