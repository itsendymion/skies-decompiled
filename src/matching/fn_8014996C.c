typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipSmokeEmitterVec3 {
    f32 x;
    f32 y;
    f32 z;
} ShipSmokeEmitterVec3;

typedef struct ShipSmokeEmitterSlot {
    ShipSmokeEmitterVec3 position_00;
    s32 angle_0C;
    s32 timer_10;
    f32 scale_14;
} ShipSmokeEmitterSlot;

typedef struct ShipSmokeEmitterSlotList {
    struct ShipSmokeEmitterTask **entries_00;
    u32 used_04;
} ShipSmokeEmitterSlotList;

typedef struct ShipSmokeEmitterParticle {
    u32 flags_00;
    u8 pad_04[0x20];
    f32 rate_24;
    u8 pad_28[0x38];
    u8 record_60[0x60];
    u8 matrix_C0[0x40];
} ShipSmokeEmitterParticle;

typedef struct ShipSmokeEmitterResourceInner {
    u8 pad_00[0x8];
    void *field_08;
} ShipSmokeEmitterResourceInner;

typedef struct ShipSmokeEmitterResource {
    ShipSmokeEmitterResourceInner *inner_00;
} ShipSmokeEmitterResource;

typedef struct ShipSmokeEmitterSettings {
    u8 pad_00[0x20];
    u8 record_20[0x20];
    s32 value_40;
    u32 mode_44;
    u8 pad_48[0x1C];
    f32 spin_64;
    u8 pad_68[0x14];
    s32 fixed_7C;
    u8 pad_80[0x30];
    s32 timer_max_B0;
    s32 timer_min_B4;
} ShipSmokeEmitterSettings;

typedef struct ShipSmokeEmitterParameters {
    u32 frame_00;
    ShipSmokeEmitterSettings settings_04;
} ShipSmokeEmitterParameters;

typedef struct ShipSmokeEmitterContainer {
    u32 pad_00;
    s32 id_04;
    u8 pad_08[0x8];
    ShipSmokeEmitterParameters *parameters_10;
    u8 pad_14[0x24];
    struct ShipSmokeEmitterTask *child_38;
} ShipSmokeEmitterContainer;

typedef struct ShipSmokeEmitterRecordTask {
    u8 pad_000[0x178];
    s32 field_178;
    u8 pad_17C[0x24];
    s32 ready_1A0;
    u8 pad_1A4[0xBC];
    void *callback_260;
    u8 pad_264[0xB8];
    void *callback_31C;
} ShipSmokeEmitterRecordTask;

typedef struct ShipSmokeEmitterOwner {
    u8 pad_000[0x14];
    s32 field_14;
    s32 field_18;
    u8 pad_01C[0x10];
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    ShipSmokeEmitterVec3 origin_38;
    u8 pad_044[0xC];
    ShipSmokeEmitterVec3 scale_50;
    ShipSmokeEmitterVec3 velocity_5C;
    u8 pad_068[0x7C];
    s32 field_E4;
    u8 pad_0E8[0x18];
    ShipSmokeEmitterResource *resource_100;
    u8 pad_104[0x74];
    unsigned short kind_178;
    s16 id_17A;
    u8 pad_17C[0x40];
    s32 field_1BC;
    u8 pad_1C0[0x8];
    ShipSmokeEmitterContainer *container_1C8;
    u8 pad_1CC[0xC];
    ShipSmokeEmitterRecordTask *record_task_1D8;
    u8 pad_1DC[0x10];
    u8 field_1EC;
    u8 pad_1ED[0xD];
    s8 pending_1FA;
    s8 active_1FB;
    s16 delay_1FC;
    u16 field_1FE;
    u8 pad_200[0x2C];
    u16 count_22C;
    u8 pad_22E[0x8];
    u16 capacity_236;
    u16 index_238;
    u8 pad_23A[0x1E];
    f32 speed_258;
    ShipSmokeEmitterSlot *slots_25C;
    ShipSmokeEmitterParticle *particle_260;
    ShipSmokeEmitterSlotList *list_264;
    s32 field_268;
    u8 field_26C;
} ShipSmokeEmitterOwner;

typedef struct ShipSmokeEmitterTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 field_1B;
    u8 pad_1C[0x8];
    ShipSmokeEmitterOwner *owner_24;
} ShipSmokeEmitterTask;

typedef struct ShipSmokeEmitterGlobal {
    u32 pad_00;
    s32 state_04;
    u8 pad_08[0xC];
} ShipSmokeEmitterGlobal;

extern ShipSmokeEmitterGlobal party_route;
extern const f32 lbl_8034A6E4;   /* 0.0f */
extern const f32 lbl_8034A6EC;   /* 1.0f */
extern const f32 lbl_8034A6F0;   /* 1/32768 */
extern const f32 lbl_8034A6F4;   /* 182.04445 */
extern const f32 lbl_8034A6F8;   /* 90.0f */

extern void actor_script_state_create(ShipSmokeEmitterTask *task);
extern s32 script_actor_step(ShipSmokeEmitterOwner *owner);
extern s32 actor_poll_sync_record(ShipSmokeEmitterOwner *owner);
extern void actor_script_state_free(ShipSmokeEmitterOwner *owner);
extern void effect_attach_apply_if_fixed(ShipSmokeEmitterOwner *owner);
extern void effect_motion_start(ShipSmokeEmitterOwner *owner, s32 index, f32 value);
extern void effect_chunk_select(ShipSmokeEmitterOwner *owner, s32 index);
extern void *object_texture_list(ShipSmokeEmitterOwner *owner);
extern s32 texture_cache_register_list(ShipSmokeEmitterResource *resource);
extern void texture_cache_release_list(ShipSmokeEmitterResource *resource, s32 force);
extern void debug_print_compiled_out(const char *format, ...);
extern void *arena_allocate_counted_list0(s32 value, u32 size);
extern void ship_particle_emitter_setup_record(ShipSmokeEmitterOwner *owner, void *data);
extern void effect_emitter_pose_resolve(ShipSmokeEmitterOwner *owner, void *matrix);
extern s32 render_texture_select_list(void *resource);
extern s32 draw_context_push(const void *record);
extern void effect_attach_record_apply(ShipSmokeEmitterOwner *owner, void *record);
extern void slot_list_release_children(ShipSmokeEmitterSlotList *list, s32 count);
extern void slot_list_free(ShipSmokeEmitterSlotList *list, s32 count);
extern void ring_emitter_entries_init(ShipSmokeEmitterOwner *owner);
extern void emitter_free_two_lists(ShipSmokeEmitterOwner *owner);
extern ShipSmokeEmitterTask *slot_list_find_finished(ShipSmokeEmitterSlotList *list, s32 count);
extern ShipSmokeEmitterTask *task_create_payload_after_parent(ShipSmokeEmitterTask *parent, void *callback, s32 size);
extern void ship_smoke_particle_task(void);
extern void ship_particle_state_copy_jittered(ShipSmokeEmitterParticle *source, void *destination);
extern u32 game_rand(void);
extern void point_on_horizontal_circle(ShipSmokeEmitterVec3 *out, const ShipSmokeEmitterVec3 *base, f32 scale, s32 angle);
extern void point_push_from_centre(f32 scale, ShipSmokeEmitterVec3 *out, const ShipSmokeEmitterVec3 *base, s32 mode);
extern void route_task_release(ShipSmokeEmitterTask *task);
extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void *record);

/* Translation-unit .rodata pool (retail base lbl_802B3918, addressed as
 * r22 + offset): zero vectors at 0x802B3918 and 0x802B3924 (the latter read
 * by ship_smoke_particle_task as ship_smoke_pivot) are matching-only layout declarations that
 * place this function's own zero origin at +0x18 (0x802B3930). */
static const ShipSmokeEmitterVec3 pool_zero_3918 = { 0.0f, 0.0f, 0.0f };
static const ShipSmokeEmitterVec3 pool_zero_3924 = { 0.0f, 0.0f, 0.0f };
static const ShipSmokeEmitterVec3 zero_origin = { 0.0f, 0.0f, 0.0f };

/* Matching-only emission-order aid: ship_actor_create_script_state's format string (retail
 * lbl_802B393C) sits between this unit's zero vectors and its own strings in
 * the shared .rodata pool lbl_802B3918; this accessor is dropped by the
 * function selector. */
static const char *fn_8014996C_pool(void)
{
    return "ERROR:sb_geff_scptTskInit twice call!! #%d (%s)";
}

static inline s32 busy_window(void)
{
    s32 busy = 0;
    ShipSmokeEmitterGlobal *global = &party_route;
    if (global->state_04 >= 500 && global->state_04 < 600) {
        busy = 1;
    }
    busy = busy != 0;
    return busy;
}

static inline void insert_child(ShipSmokeEmitterOwner *owner, ShipSmokeEmitterTask *child)
{
    ShipSmokeEmitterTask **entry;
    s32 j;

    entry = owner->list_264->entries_00;
    for (j = 0; j < owner->capacity_236; entry++, j++) {
        if (*entry == 0) {
            child->owner_24->index_238 = (u16)j;
            *entry = child;
            owner->list_264->used_04++;
            break;
        }
    }
    if (j == owner->capacity_236) {
        child->state_19 = 0xFF;
    }
}

static inline ShipSmokeEmitterTask *spawn_child(ShipSmokeEmitterTask *task, ShipSmokeEmitterOwner *owner)
{
    ShipSmokeEmitterContainer *container;
    u16 kind;
    ShipSmokeEmitterTask *child;

    container = owner->container_1C8;
    kind = owner->kind_178;
    child = task_create_payload_after_parent(task, (void *)ship_smoke_particle_task, 0x270);
    if (child == 0) {
        debug_print_compiled_out("Effect: Particle task make failed.");
    }
    child->flags_18 |= 1;
    child->owner_24 = (ShipSmokeEmitterOwner *)((u8 *)child + 0x40);
    if (child != 0) {
        ShipSmokeEmitterOwner *inner = child->owner_24;
        inner->container_1C8 = container;
        if (container->child_38 == 0) {
            container->child_38 = child;
        }
        inner->record_task_1D8 = 0;
        inner->field_268 = 0;
        inner->list_264 = 0;
        inner->particle_260 = 0;
        inner->slots_25C = 0;
        inner->field_14 = -1;
        inner->field_18 = 0;
        inner->field_30 = 8;
        inner->field_34 = 6;
        inner->kind_178 = kind;
        inner->id_17A = (s16)container->id_04;
        inner->field_1BC = 0;
        child->owner_24->field_E4 = task->owner_24->field_E4;
        child->owner_24->field_2C = task->owner_24->field_2C;
    }
    return child;
}

void ship_smoke_emitter(ShipSmokeEmitterTask *task)
{
    ShipSmokeEmitterOwner *owner = task->owner_24;
    ShipSmokeEmitterSlot *slots;
    ShipSmokeEmitterRecordTask *record_task;
    ShipSmokeEmitterParticle *particle;
    ShipSmokeEmitterSlot *slot;
    ShipSmokeEmitterSettings *settings = &owner->container_1C8->parameters_10->settings_04;
    ShipSmokeEmitterParticle *source;
    ShipSmokeEmitterParticle *fresh;
    ShipSmokeEmitterTask *found;
    void *data;
    s32 ready;
    s32 range;
    s32 i;
    s32 fixed;
    s32 j;
    f32 spin;
    f32 angle;

    if ((task->flags_18 & 0x20) || (task->flags_18 & 0x40)) {
        task->state_19 = 0xFF;
    }
    switch (task->state_19) {
    case 0:
        task->field_1B = 0xFA;
        owner->field_26C = 1;
        if (owner->container_1C8->parameters_10->frame_00 < 0x37) {
            task->state_19 = 4;
            break;
        }
        actor_script_state_create(task);
        record_task = owner->record_task_1D8;
        if (record_task != 0) {
            record_task->ready_1A0 = 0;
            record_task->callback_260 = (void *)effect_callback0_empty;
            record_task->callback_31C = (void *)particle_emitter_callback13;
        }
        effect_attach_apply_if_fixed(owner);
        effect_motion_start(owner, 0, lbl_8034A6EC);
        effect_chunk_select(owner, 1);
        owner->resource_100 = object_texture_list(owner);
        if (owner->resource_100 != 0 && texture_cache_register_list(owner->resource_100) == -1) {
            debug_print_compiled_out("eff_smoke3: Texture Load failed.");
        }
        data = arena_allocate_counted_list0(1, 0x108);
        ship_particle_emitter_setup_record(owner, data);
        owner->particle_260 = data;
        if (settings->mode_44 != 0) {
            task->owner_24->pending_1FA = 1;
            task->state_19 = 2;
        } else {
            task->owner_24->active_1FB = 1;
            task->state_19 = 1;
        }
        /* fall through */
    case 1:
        if (owner->list_264 != 0) {
            if (owner->list_264->used_04 != 0) {
                particle = owner->particle_260;
                task->state_19 = 2;
                ready = script_actor_step(owner);
                effect_emitter_pose_resolve(owner, particle->matrix_C0);
                task->state_19 = 1;
                if (particle->flags_00 & 2) {
                    owner->field_1FE = 0;
                    render_texture_select_list(owner->resource_100);
                    draw_context_push(particle->record_60);
                }
            } else if (!busy_window()) {
                ready = script_actor_step(owner);
            }
        } else if (!busy_window()) {
            ready = script_actor_step(owner);
        }
        if (!busy_window() && ready != 0 && settings->mode_44 != 0 && actor_poll_sync_record(owner) == 1) {
            task->owner_24->pending_1FA = 1;
            task->state_19 = 2;
        }
        break;

    case 2:
        source = owner->particle_260;
        record_task = owner->record_task_1D8;
        if (owner->pending_1FA != 0) {
            j = (s32)(f32)__fabs((f32)settings->value_40);
            if (j == 1) {
                effect_attach_record_apply(owner, settings->record_20);
            } else if (j == 0) {
                record_task->field_178 = 0;
            }
            if (owner->list_264 != 0 && owner->list_264->used_04 != 0) {
                slot_list_release_children(owner->list_264, owner->capacity_236);
            }
            owner->field_1EC = 0;
            ring_emitter_entries_init(owner);
            owner->pending_1FA = 0;
            slots = owner->slots_25C;
        } else {
            slots = owner->slots_25C;
        }
        script_actor_step(owner);
        effect_emitter_pose_resolve(owner, source->matrix_C0);
        owner->velocity_5C.x = owner->scale_50.x * (source->rate_24 - lbl_8034A6EC);
        owner->velocity_5C.y = owner->scale_50.y * (source->rate_24 - lbl_8034A6EC);
        owner->velocity_5C.z = owner->scale_50.z * (source->rate_24 - lbl_8034A6EC);
        if (owner->delay_1FC > 0) {
            owner->delay_1FC--;
        } else if (owner->delay_1FC == 0) {
            task->state_19 = 1;
            if (source->flags_00 & 2) {
                owner->field_1FE = 0;
                render_texture_select_list(owner->resource_100);
                draw_context_push(source->record_60);
            }
            break;
        }
        slot = slots;
        i = 0;
        fixed = settings->fixed_7C;
        range = settings->timer_max_B0 - settings->timer_min_B4;
        if (range < 0) {
            range = 0;
        }
        spin = settings->spin_64;
        for (; i < owner->count_22C; i++, slot++) {
            if (slot->timer_10 == 0) {
                found = 0;
                if (owner->list_264->used_04 >= (u32)(owner->capacity_236 - 1)) {
                    found = slot_list_find_finished(owner->list_264, owner->capacity_236);
                }
                if (found != 0) {
                    found->state_19 = 6;
                } else {
                    found = spawn_child(task, owner);
                    insert_child(owner, found);
                }
                found->owner_24->particle_260 = arena_allocate_counted_list0(1, 0x80);
                ship_particle_state_copy_jittered(source, found->owner_24->particle_260);
                {
                    fresh = found->owner_24->particle_260;
                    if (spin != lbl_8034A6E4) {
                        if (fixed != 0) {
                            angle = slots->scale_14 * (lbl_8034A6F0 * (f32)(s32)game_rand());
                            point_on_horizontal_circle(&slot->position_00, &zero_origin, spin, (s32)angle);
                            ((s32 *)fresh)[4] = (s32)(lbl_8034A6F4 * (-angle - lbl_8034A6F8));
                        } else {
                            ((s32 *)fresh)[4] = -0x4000 - slot->angle_0C;
                        }
                        point_push_from_centre(owner->speed_258 * (lbl_8034A6F0 * (f32)(s32)game_rand()), &found->owner_24->origin_38, &zero_origin, 1);
                    } else if (fixed == 0) {
                        ((s32 *)fresh)[4] = -0x4000 - slot->angle_0C;
                    }
                }
                found->owner_24->origin_38 = slot->position_00;
                slot->timer_10 = (s16)settings->timer_min_B4 + (s32)((f32)range * (lbl_8034A6F0 * (f32)(s32)game_rand()));
                if (slot->timer_10 == 0) {
                    slot->timer_10 = 1;
                }
            } else {
                slot->timer_10--;
            }
        }
        if (source->flags_00 & 2) {
            owner->field_1FE = 0;
            render_texture_select_list(owner->resource_100);
            draw_context_push(source->record_60);
        }
        break;

    case 3:
    case 0xFF:
        actor_script_state_free(owner);
        slot_list_free(owner->list_264, owner->capacity_236);
        if (owner->resource_100 != 0 && owner->resource_100->inner_00->field_08 != 0) {
            texture_cache_release_list(owner->resource_100, 0);
        }
        emitter_free_two_lists(owner);
        owner->list_264 = 0;
        owner->particle_260 = 0;
        owner->slots_25C = 0;
        route_task_release(task);
        break;

    case 4:
        if (owner->container_1C8->parameters_10->frame_00 >= 0x37) {
            task->state_19 = 0;
        }
        break;
    case 0xFE: /* extra label: retail splits the tree at 4 with a `cmpwi 0xff; beq; bge; b` leaf */
    default:
        break;
    }
}
