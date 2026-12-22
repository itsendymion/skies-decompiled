typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Task Task;
typedef struct Owner Owner;
typedef struct Settings Settings;
typedef struct Group Group;
typedef struct RecordTask RecordTask;
typedef struct Resource Resource;
typedef struct ResourceInner ResourceInner;
typedef struct Slot Slot;
typedef struct ParentPayload ParentPayload;
typedef struct ChildPayload ChildPayload;
typedef struct Vec3 Vec3;

struct Vec3 { f32 x, y, z; };

struct Task {
    u8 pad_00[0x0c];
    void *list_0c;
    u8 pad_10[8];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a;
    u8 priority_1b;
    u8 pad_1c[4];
    f32 field_20;
    Owner *owner_24;
};

struct Settings {
    u32 frame_00;
    u8 pad_04[0x10 - 0x04];
    s32 mode_10;
    u8 pad_14[0x24 - 0x14];
    Vec3 position_24;
    u8 pad_30[0x44 - 0x30];
    s32 position_mode_44;
    u32 active_mode_48;
    u8 pad_4c[0x68 - 0x4c];
    f32 spread_68;
    u8 pad_6c[0x80 - 0x6c];
    u32 direction_mode_80;
    u8 pad_84[0xb4 - 0x84];
    u32 countdown_max_b4;
    u32 countdown_min_b8;
};

struct Group {
    u8 pad_00[0x10];
    Settings *settings_10;
};

struct RecordTask {
    u8 pad_000[0x178];
    s32 id_178;
    u8 pad_17c[0x1a0 - 0x17c];
    s32 ready_1a0;
    u8 pad_1a4[0x260 - 0x1a4];
    void *callback_260;
    u8 pad_264[0x31c - 0x264];
    void *callback_31c;
};

struct Resource { ResourceInner *inner_00; };
struct ResourceInner { u8 pad_00[8]; void *field_08; };

struct Slot {
    Vec3 position_00;
    s32 angle_0c;
    s32 countdown_10;
    f32 random_14;
};

struct ChildPayload {
    u32 words_00[4];
    s32 direction_10;
    u32 words_14[4];
    f32 field_24;
    f32 field_28;
    u32 words_2c[21];
};

struct ParentPayload {
    u32 flags_00;
    f32 random_24_range_04;
    f32 random_28_range_08;
    s32 angle_0c;
    u8 pad_10[0x24 - 0x10];
    f32 position_scale_24;
    u8 pad_28[0x60 - 0x28];
    u8 object_60[0x28];
    ChildPayload child_template_88;
};

typedef struct ExternalTask {
    Task **tasks_00;
    u32 active_count_04;
} ExternalTask;

struct Owner {
    u8 pad_000[0x18];
    u32 flags_18;
    u8 pad_01c[0x38 - 0x1c];
    Vec3 position_38;
    u8 pad_044[0x50 - 0x44];
    Vec3 source_position_50;
    Vec3 derived_position_5c;
    u8 pad_068[0x100 - 0x68];
    Resource *resource_100;
    u8 pad_104[0x178 - 0x104];
    u16 id_178;
    u8 pad_17a[0x1c8 - 0x17a];
    Group *group_1c8;
    u8 pad_1cc[0x1d8 - 0x1cc];
    RecordTask *record_task_1d8;
    s32 cleanup_gate_1dc;
    u8 pad_1e0[0x1ec - 0x1e0];
    s8 field_1ec;
    u8 pad_1ed[0x1fa - 0x1ed];
    s8 pending_1fa;
    s8 active_1fb;
    s16 delay_1fc;
    u16 auxiliary_1fe;
    u8 pad_200[0x22c - 0x200];
    u16 slot_count_22c;
    u8 pad_22e[0x236 - 0x22e];
    u16 selector_236;
    u16 child_index_238;
    u8 pad_23a[0x258 - 0x23a];
    f32 scale_258;
    Slot *slots_25c;
    ParentPayload *parent_payload_260;
    ExternalTask *external_task_264;
    u8 pad_268[4];
    u8 marker_26c;
};

typedef struct FrameGlobal {
    u32 field_00;
    s32 frame_04;
    u8 pad_08[0x14 - 0x08];
} FrameGlobal;

typedef struct ModeGlobal {
    u8 pad_00[0x18];
    s32 mode_18;
} ModeGlobal;

extern FrameGlobal party_route;
extern ModeGlobal main_mode_states;
extern const Vec3 burst_emitter_circle_centre;
extern char burst_emitter_message[];

extern f64 __fabs(f64 value);
extern u32 game_rand(void);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *allocation);
extern void actor_script_state_create(Task *task);
extern s32 script_actor_step(Owner *owner);
extern s32 actor_poll_sync_record(Owner *owner);
extern void actor_script_state_free(Owner *owner);
extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);
extern void effect_attach_apply_if_fixed(Owner *owner);
extern void effect_motion_start(Owner *owner, s32 index, f32 value);
extern void effect_chunk_select(Owner *owner, s32 index);
extern Resource *object_texture_list(Owner *owner);
extern s32 texture_cache_register_list(Resource *resource);
extern void debug_print_compiled_out(const char *format, ...);
extern void render_matrix_transform_point(const void *matrix, Vec3 *input, Vec3 *output);
extern void emitter_rebuild_state(Owner *owner, ParentPayload *payload);
extern void effect_attach_record_apply(Owner *owner, Vec3 *position);
extern void slot_list_release_children(ExternalTask *external_task, s32 count);
extern void ring_emitter_entries_init(Owner *owner);
extern void attached_actor_pose(Owner *owner);
extern void effect_emitter_pose_resolve(Owner *owner, void *object);
extern void render_texture_select_list(Resource *resource);
extern void draw_context_push(void *object);
extern Task *slot_list_find_finished(ExternalTask *external_task, s32 count);
extern Task *effect_child_spawn(Task *task, void *callback, u16 id, Group *group);
extern void child_particle_task(Task *task);
extern void point_on_horizontal_circle(Vec3 *out, const Vec3 *base, f32 scale, s32 angle);
extern void point_push_from_centre(Vec3 *position, const Vec3 *base, f32 scale, s32 mode);
extern void slot_list_free(void *external_task, s32 count);
extern void texture_cache_release_list(Resource *resource, s32 mode);
extern void route_task_release(Task *task);
extern void effect_particles_run(void *list);

static inline s32 frame_is_blocked(void)
{
    s32 blocked = 0;
    if (party_route.frame_04 >= 500 &&
        party_route.frame_04 < 600) {
        blocked = 1;
    }
    return blocked ? 1 : 0;
}

static inline void release_allocation(void *allocation)
{
    if (allocation != 0) arena_free_list0(allocation);
}

void burst_emitter_task(Task *task)
{
    Settings *settings;
    Owner *owner;
    ParentPayload *payload;
    s32 ready;

    owner = task->owner_24;
    settings = owner->group_1c8->settings_10;
    if ((task->flags_18 & 0x20) != 0 || (task->flags_18 & 0x40) != 0)
        task->state_19 = 0xff;
    if (main_mode_states.mode_18 == 0xf)
        task->state_19 = 0xff;

    switch (task->state_19) {
    case 0: {
        s32 mode;
        Vec3 temp;

        task->priority_1b = 0xfa;
        owner->marker_26c = 1;
        if (owner->group_1c8->settings_10->frame_00 < 0x37) {
            task->state_19 = 4;
            break;
        }
        actor_script_state_create(task);
        if (owner->record_task_1d8 != 0) {
            RecordTask *record_task = owner->record_task_1d8;
            record_task->ready_1a0 = 0;
            record_task->callback_260 = (void *)effect_callback0_empty;
            record_task->callback_31c = (void *)particle_emitter_callback13;
        }
        effect_attach_apply_if_fixed(owner);
        effect_motion_start(owner, 0, 1.0f);
        effect_chunk_select(owner, 1);
        owner->resource_100 = object_texture_list(owner);
        if (owner->resource_100 != 0 && texture_cache_register_list(owner->resource_100) == -1)
            debug_print_compiled_out(burst_emitter_message);
        payload = arena_allocate_counted_list0(1, 0x108);
        emitter_rebuild_state(owner, payload);
        owner->parent_payload_260 = payload;
        mode = (s32)owner->group_1c8->settings_10->frame_00 > 3 ? owner->group_1c8->settings_10->mode_10 : 0;
        if (mode == 0) {
            f32 maximum;
            render_matrix_transform_point(0, &owner->position_38, &temp);
            maximum = -32.0f;
            task->field_20 = -100.0f + temp.z;
            if (task->field_20 > maximum)
                task->field_20 = maximum;
        } else if (mode == 0xff) {
            task->field_20 = -16.0f;
        } else if (mode >= 0x100) {
            task->field_20 = -240.0f - (f32)(mode - 0x100);
        } else if (mode > 0) {
            task->field_20 = -200.0f;
        }
        if (settings->active_mode_48 != 0) {
            task->owner_24->pending_1fa = 1;
            task->state_19 = 2;
        } else {
            task->owner_24->active_1fb = 1;
            task->state_19 = 1;
        }
    }
    case 1:
        if (owner->external_task_264 != 0) {
            if (owner->external_task_264->active_count_04 != 0) {
                payload = owner->parent_payload_260;
                task->state_19 = 2;
                ready = script_actor_step(owner);
                effect_emitter_pose_resolve(owner, (u8 *)payload + 0xc0);
                task->state_19 = 1;
                if ((payload->flags_00 & 2) != 0) {
                    owner->auxiliary_1fe = 0;
                    render_texture_select_list(owner->resource_100);
                    draw_context_push(payload->object_60);
                }
            } else if (!frame_is_blocked()) {
                ready = script_actor_step(owner);
            }
        } else if (!frame_is_blocked()) {
            ready = script_actor_step(owner);
        }
        if (!frame_is_blocked() && ready != 0 && settings->active_mode_48 != 0 && actor_poll_sync_record(owner) == 1) {
            task->owner_24->pending_1fa = 1;
            task->state_19 = 2;
        }
        break;
    case 2: {
        RecordTask *record_task;
        Slot *slots;
        Slot *slot;
        Task *child;
        ChildPayload *child_payload;
        ParentPayload *payload;
        s32 countdown_range;
        s32 index;
        s32 direction_mode;
        f32 spread;

        payload = owner->parent_payload_260;
        record_task = owner->record_task_1d8;
        if (owner->pending_1fa != 0) {
            s32 position_mode = (s32)(f32)__fabs((f32)settings->position_mode_44);
            if (position_mode == 1) {
                effect_attach_record_apply(owner, &settings->position_24);
            } else if (position_mode == 0) {
                record_task->id_178 = 0;
            }
            if (owner->external_task_264 != 0 && owner->external_task_264->active_count_04 != 0)
                slot_list_release_children(owner->external_task_264, owner->selector_236);
            owner->field_1ec = 0;
            ring_emitter_entries_init(owner);
            owner->pending_1fa = 0;
            slots = owner->slots_25c;
        } else {
            slots = owner->slots_25c;
        }
        if (frame_is_blocked())
            attached_actor_pose(owner);
        else
            script_actor_step(owner);
        effect_emitter_pose_resolve(owner, (u8 *)payload + 0xc0);
        {
            f32 scale = payload->position_scale_24 - 1.0f;
            owner->derived_position_5c.x = owner->source_position_50.x * scale;
            owner->derived_position_5c.y = owner->source_position_50.y * scale;
            owner->derived_position_5c.z = owner->source_position_50.z * scale;
        }
        if (owner->delay_1fc > 0) {
            owner->delay_1fc--;
        } else if (owner->delay_1fc == 0) {
            task->state_19 = 1;
            if ((payload->flags_00 & 2) != 0) {
                owner->auxiliary_1fe = 0;
                render_texture_select_list(owner->resource_100);
                draw_context_push(payload->object_60);
            }
            break;
        }
        {
            s32 countdown_min = (s32)settings->countdown_min_b8;
            s32 countdown_max = (s32)settings->countdown_max_b4;

            slot = slots;
            index = 0;
            direction_mode = settings->direction_mode_80;
            countdown_range = (s32)((u32)countdown_max - (u32)countdown_min);
            if (countdown_range < 0)
                countdown_range = 0;
            spread = settings->spread_68;
        }
        for (; index < owner->slot_count_22c; index++, slot++) {
            if (slot->countdown_10 == 0) {
            child = 0;
            if (owner->external_task_264->active_count_04 >= owner->selector_236 - 1)
                child = slot_list_find_finished(owner->external_task_264, owner->selector_236);
            if (child != 0) {
                child->state_19 = 6;
            } else {
                s32 child_index;
                Task **child_slot;

                child = effect_child_spawn(task, child_particle_task, owner->id_178, owner->group_1c8);
                child_slot = owner->external_task_264->tasks_00;
                for (child_index = 0; child_index < owner->selector_236; child_slot++, child_index++) {
                    if (*child_slot == 0) {
                        child->owner_24->child_index_238 = child_index;
                        *child_slot = child;
                        owner->external_task_264->active_count_04++;
                        break;
                    }
                }
                if (child_index == owner->selector_236)
                    child->state_19 = 0xff;
            }
            child->owner_24->parent_payload_260 = arena_allocate_counted_list0(1, 0x80);
            child_payload = (ChildPayload *)child->owner_24->parent_payload_260;
            *child_payload = payload->child_template_88;
            child_payload->field_24 += payload->random_24_range_04 * (0.000030517578f * (f32)(s32)game_rand());
            child_payload->field_28 += payload->random_28_range_08 * (0.000030517578f * (f32)(s32)game_rand());
            child_payload = (ChildPayload *)child->owner_24->parent_payload_260;
            if (spread) {
                if (direction_mode != 0) {
                    f32 angle = slots->random_14 * (0.000030517578f * (f32)(s32)game_rand());
                    point_on_horizontal_circle(&slot->position_00, &burst_emitter_circle_centre, spread, (s32)angle);
                    child_payload->direction_10 = (s32)(182.04445f * (-angle - 90.0f));
                } else {
                    child_payload->direction_10 = (s32)(0xFFFFC000u - (u32)slot->angle_0c);
                }
                child->owner_24->position_38 = slot->position_00;
                point_push_from_centre(&child->owner_24->position_38, &burst_emitter_circle_centre,
                            owner->scale_258 * (0.000030517578f * (f32)(s32)game_rand()), 1);
            } else {
                if (direction_mode == 0)
                    child_payload->direction_10 = (s32)(0xFFFFC000u - (u32)slot->angle_0c);
                child->owner_24->position_38 = burst_emitter_circle_centre;
            }
            slot->countdown_10 =
                (s16)settings->countdown_min_b8 + (s32)((f32)countdown_range * (0.000030517578f * (f32)(s32)game_rand()));
            if (slot->countdown_10 == 0)
                slot->countdown_10 = 1;
            } else {
                slot->countdown_10 = (s32)((u32)slot->countdown_10 - 1);
            }
        }
        if ((payload->flags_00 & 2) != 0) {
            owner->auxiliary_1fe = 0;
            render_texture_select_list(owner->resource_100);
            draw_context_push(payload->object_60);
        }
        break;
    }
    case 3:
    case 0xff: {
        Slot *slots;
        ParentPayload *parent_payload;

        actor_script_state_free(owner);
        slot_list_free(owner->external_task_264, owner->selector_236);
        if (owner->resource_100 != 0 && owner->resource_100->inner_00->field_08 != 0)
            texture_cache_release_list(owner->resource_100, 0);
        slots = owner->slots_25c;
        parent_payload = owner->parent_payload_260;
        if (slots != 0)
            release_allocation(slots);
        if (parent_payload != 0)
            release_allocation(parent_payload);
        owner->external_task_264 = 0;
        owner->parent_payload_260 = 0;
        owner->slots_25c = 0;
        route_task_release(task);
        break;
    }
    case 4:
        if (owner->group_1c8->settings_10->frame_00 >= 0x37)
            task->state_19 = 0;
        break;
    case 5:
    default:
        break;
    }
    effect_particles_run(task->list_0c);
}
