typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Task Task;
typedef struct Owner Owner;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Settings {
    u32 frame_00;
    u8 pad_004[0x24 - 0x04];
    u8 descriptor_024[0x20];
    s32 mode_044;
    f32 scale_048;
    u32 slot_count_04C;
    u32 optional_mode_050;
    f32 random_scale_054;
    u8 holder_values_058[0x38];
    u32 delay_090;
} Settings;

typedef struct Container {
    u8 pad_00[0x10];
    Settings *settings_10;
} Container;

typedef struct RecordTask {
    u8 pad_000[0x178];
    s32 state_178;
    u8 pad_17C[0x1A0 - 0x17C];
    s32 ready_1A0;
} RecordTask;

typedef struct SpawnSlot {
    Vec3 offset_00;
    u32 value_0C;
    s32 countdown_10;
    u32 value_14;
} SpawnSlot;

typedef struct Holder7C {
    u32 value_00;
    Vec3 *origin_04;
    Vec3 *direction_08;
    u8 pad_0C[0x24 - 0x0C];
    f32 base_24;
    f32 range_28;
    f32 base_2C;
    f32 range_30;
    u8 pad_34[0x68 - 0x34];
    u32 value_68;
    u32 value_6C;
    u8 pad_70[0x7C - 0x70];
} Holder7C;

struct Task {
    u8 pad_00[0x0C];
    void *link_0C;
    u8 pad_10[0x18 - 0x10];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 priority_1B;
    u8 pad_1C[4];
    f32 value_20;
    Owner *owner_24;
};

typedef struct ResourceInner {
    u8 pad_00[8];
    void *field_08;
} ResourceInner;

typedef struct Resource {
    ResourceInner *inner_00;
} Resource;

struct Owner {
    u8 pad_000[0x38];
    Vec3 child_position_038;
    u32 child_values_044[3];
    u8 pad_050[0x100 - 0x50];
    Resource *resource_100;
    u8 pad_104[0x16C - 0x104];
    s16 field_16C;
    u8 pad_16E[2];
    s16 field_170;
    s16 field_172;
    u8 pad_174[4];
    u16 child_kind_178;
    u8 pad_17A[0x1C8 - 0x17A];
    Container *container_1C8;
    u8 pad_1CC[0x1D8 - 0x1CC];
    RecordTask *record_task_1D8;
    u8 pad_1DC[0x1FA - 0x1DC];
    s8 pending_1FA;
    s8 active_1FB;
    s16 delay_1FC;
    u8 pad_1FE[0x20C - 0x1FE];
    Vec3 direction_20C;
    u8 pad_218[4];
    u8 mode_21C;
    u8 pad_21D[0x22C - 0x21D];
    u16 slot_count_22C;
    u16 child_delay_22E;
    u16 random_range_230;
    u16 live_child_count_232;
    u16 pad_234;
    u16 resource_count_236;
    u16 resource_index_238;
    u8 pad_23A[0x24C - 0x23A];
    Vec3 position_24C;
    f32 random_scale_258;
    union {
        SpawnSlot *slots;  /* emitter: spawn slot array */
        Task *parent_task; /* spawned child: the emitter task that created it */
    } link_25C;
    Holder7C *holder_260;
    void *resource_list_264;
    u8 pad_268[4];
    u8 marker_26C;
};

typedef struct Global {
    u8 pad_00[0x18];
    s32 state_18;
} Global;

extern Global main_mode_states;
extern Vec3 smoke_emitter_base;

extern double __fabs(double value);
extern void actor_script_state_create(Task *task);
extern void script_handler_install(Owner *owner, s32 index, void *callback);
extern s32 script_actor_step(Owner *owner);
extern void actor_script_state_free(Owner *owner);
extern void route_task_release(Task *task);
extern void effect_object_resolve_placement(Owner *owner);
extern void effect_attach_record_apply(Owner *owner, void *descriptor);
extern void attached_actor_pose(Owner *owner);
extern void *object_texture_list(Owner *owner);
extern void texture_cache_register_list(Resource *resource);
extern void *arena_allocate_counted_list0(s32 count, s32 size);
extern void arena_free_list0(void *value);
extern void texture_cache_release_list(Resource *resource, s32 mode);
extern void smoke_emitter_setup(Owner *owner, Holder7C *holder);
extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);
extern void smoke2_child_particle_task(void);
extern Task *effect_child_spawn(Task *parent, void *callback, u16 kind, Container *container);
extern s32 slot_list_insert(void *list, Task *child, u16 count);
extern void slot_list_free(void *list, u16 count);
extern void effect_particles_run(void *link);
extern s32 game_rand(void);
extern void point_on_horizontal_circle(Vec3 *out, Vec3 *base, f32 scale, s32 angle);
extern void point_push_from_origin(Vec3 *point, Vec3 *origin, f32 distance);

/* Null-safe allocation release boundary visible in retail's nested checks. */
static inline void release_allocation(void *allocation) {
    if (allocation != 0) arena_free_list0(allocation);
}
static inline void clear_slots(Owner *owner) {
    if (owner->link_25C.slots != 0) {
        arena_free_list0(owner->link_25C.slots);
        owner->link_25C.slots = 0;
    }
}

/*
 * Emitter task: state 0 initialises the owner (callbacks, resource, a fresh
 * 0x7C spawn record), state 1 idles, state 2 runs the emitter (re-arming the
 * per-slot countdowns when the delay expires and spawning an smoke2_child_particle_task child
 * for every slot whose countdown reached zero), states 3/0xFF release
 * everything and state 4 waits for the frame threshold.
 */
void smoke_emitter_task(Task *task) {
    Holder7C *child_holder;
    RecordTask *record_task;
    f32 saved_x;
    f32 saved_y;
    f32 saved_z;
    u32 saved_44;
    u32 saved_48;
    u32 saved_4C;
    SpawnSlot *spawn_slot;
    Owner *owner;
    Task *child;
    SpawnSlot *slots;
    Holder7C *holder;
    s32 spawn_index;

    owner = task->owner_24;
    owner->field_172 = 0;
    owner->field_170 = 0;
    if ((task->flags_18 & 0x20) != 0) task->state_19 = 0xFF;
    if (main_mode_states.state_18 == 0xF) task->state_19 = 0xFF;

    switch (task->state_19) {
    case 0:
        task->priority_1B = 0xFA;
        owner->marker_26C = 1;
        if (owner->container_1C8->settings_10->frame_00 < 0x25) {
            task->state_19 = 4;
            break;
        }
        actor_script_state_create(task);
        script_handler_install(owner, 0, effect_callback0_empty);
        script_handler_install(owner, 0xD, particle_emitter_callback13);
        record_task = owner->record_task_1D8;
        if (record_task != 0) record_task->ready_1A0 = 0;
        {
            Settings *settings = owner->container_1C8->settings_10;
            f32 magnitude = __fabs((f32)settings->mode_044);
            if ((s32)magnitude == 1) effect_attach_record_apply(owner, settings->descriptor_024);
        }
        owner->resource_100 = (Resource *)object_texture_list(owner);
        if (owner->resource_100 != 0) texture_cache_register_list(owner->resource_100);
        {
            Holder7C *allocated = (Holder7C *)arena_allocate_counted_list0(1, sizeof(Holder7C));
            smoke_emitter_setup(owner, allocated);
            owner->link_25C.slots = 0;
            owner->resource_list_264 = 0;
            owner->holder_260 = allocated;
        }
        task->state_19 = 1;
        /* fall through */
    case 1:
        if (owner->link_25C.slots != 0) {
            clear_slots(owner);
            owner->link_25C.slots = 0;
        }
        script_actor_step(owner);
        break;

    case 2:
        slots = owner->link_25C.slots;
        holder = owner->holder_260;
        record_task = owner->record_task_1D8;
        {
            Settings *settings = owner->container_1C8->settings_10;
            f32 magnitude = __fabs((f32)settings->mode_044);
            s32 mode = (s32)magnitude;
            if (mode == 1) {
                effect_attach_record_apply(owner, settings->descriptor_024);
            } else if (mode == 0 &&
                       (record_task->state_178 == 1 || record_task->state_178 == 3)) {
                if (owner->pending_1FA == 0) {
                    record_task->state_178 = 2;
                    attached_actor_pose(owner);
                }
                record_task->state_178 = 0;
                owner->field_16C = 0;
            }
        }
        script_actor_step(owner);
        if (owner->pending_1FA == 1) {
            slot_list_free(owner->resource_list_264, owner->resource_count_236);
            smoke_emitter_setup(owner, holder);
            owner->pending_1FA = 0;
            slots = owner->link_25C.slots;
        }
        effect_object_resolve_placement(owner);
        if (owner->delay_1FC > 0) {
            owner->delay_1FC--;
        } else if (owner->delay_1FC == 0) {
            SpawnSlot *slot;
            s32 delay_index;
            if (owner->live_child_count_232 != 0) break;
            slot = slots;
            for (delay_index = 0; delay_index < owner->slot_count_22C;
                 slot++, delay_index++) {
                if (delay_index == 0) {
                    slot->countdown_10 = 0;
                } else {
                    slot->countdown_10 = (s32)((f32)owner->random_range_230 *
                                               ((1.0f / 32768.0f) * (f32)game_rand()));
                }
            }
            owner->delay_1FC = owner->container_1C8->settings_10->delay_090 != 0
                                   ? owner->container_1C8->settings_10->delay_090
                                   : -1;
            owner->active_1FB = 1;
            owner->pending_1FA = 1;
            task->state_19 = 1;
            break;
        }

        spawn_slot = slots;
        for (spawn_index = 0; spawn_index < owner->slot_count_22C;
             spawn_slot++, spawn_index++) {
            if (spawn_slot->countdown_10 == 0) {
                saved_x = owner->child_position_038.x;
                saved_y = owner->child_position_038.y;
                saved_z = owner->child_position_038.z;
                saved_44 = owner->child_values_044[0];
                saved_48 = owner->child_values_044[1];
                saved_4C = owner->child_values_044[2];
                child = effect_child_spawn(task, smoke2_child_particle_task,
                                    owner->child_kind_178, owner->container_1C8);
                child->owner_24->holder_260 =
                    (Holder7C *)arena_allocate_counted_list0(1, sizeof(Holder7C));
                child->owner_24->resource_index_238 =
                    (u16)slot_list_insert(owner->resource_list_264, child,
                                     owner->resource_count_236);
                child_holder = child->owner_24->holder_260;
                *child_holder = *holder;
                child_holder->value_68 = 0;
                child_holder->value_6C = holder->value_6C;
                child_holder->base_24 += child_holder->range_28 *
                                         ((1.0f / 32768.0f) * (f32)game_rand());
                child_holder->base_2C += child_holder->range_30 *
                                         ((1.0f / 32768.0f) * (f32)game_rand());
                child->value_20 = -200.0f;
                if (owner->container_1C8->settings_10->optional_mode_050 == 1) {
                    f32 scale = owner->container_1C8->settings_10->scale_048;
                    Vec3 base = smoke_emitter_base;
                    s32 angle = (s32)(360.0f *
                                      ((1.0f / 32768.0f) * (f32)game_rand()));
                    point_on_horizontal_circle(&spawn_slot->offset_00, &base, scale, angle);
                }
                child->owner_24->child_position_038.x =
                    owner->position_24C.x + spawn_slot->offset_00.x;
                child->owner_24->child_position_038.y =
                    owner->position_24C.y + spawn_slot->offset_00.y;
                child->owner_24->child_position_038.z =
                    owner->position_24C.z + spawn_slot->offset_00.z;
                holder->origin_04 = &owner->position_24C;
                holder->direction_08 = &owner->direction_20C;
                point_push_from_origin(&child->owner_24->child_position_038, holder->origin_04,
                            owner->random_scale_258 *
                                ((1.0f / 32768.0f) * (f32)game_rand()));
                child->owner_24->link_25C.parent_task = task;
                spawn_slot->countdown_10 = owner->child_delay_22E;
                owner->child_position_038.x = saved_x;
                owner->child_position_038.y = saved_y;
                owner->child_position_038.z = saved_z;
                owner->child_values_044[0] = saved_44;
                owner->child_values_044[1] = saved_48;
                owner->child_values_044[2] = saved_4C;
            } else {
                spawn_slot->countdown_10--;
            }
        }
        break;

    case 3:
    case 0xFF:
        actor_script_state_free(owner);
        slot_list_free(owner->resource_list_264, owner->resource_count_236);
        if (owner->resource_100 != 0 && owner->resource_100->inner_00->field_08 != 0) {
            texture_cache_release_list(owner->resource_100, 0);
        }
        slots = owner->link_25C.slots;
        holder = owner->holder_260;
        if (slots != 0) {
            release_allocation(slots);
        }
        if (holder != 0) {
            release_allocation(holder);
        }
        owner->resource_list_264 = 0;
        owner->holder_260 = 0;
        owner->link_25C.slots = 0;
        route_task_release(task);
        break;

    case 4:
        if (owner->container_1C8->settings_10->frame_00 >= 0x25) task->state_19 = 0;
        break;

    case 0xFE:
        break;
    }

    effect_particles_run(task->link_0C);
}
