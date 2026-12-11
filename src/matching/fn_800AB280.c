typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct TrailBurstEmitterTaskObject TrailBurstEmitterTaskObject;

typedef struct TrailBurstEmitterTaskInput {
    u32 frame_00;
    u8 pad_04[0x20];
    u8 transform_24[0x20];
    s32 mode_44;
    u8 pad_48[0x1C];
    s32 burst_64;
    u8 pad_68[0xC];
    s32 limit_74;
    u8 pad_78[4];
    s32 lead_7C;
    u32 tail_80;
    u8 pad_84[0x3C];
    s32 period_C0;
    u32 bursts_C4;
} TrailBurstEmitterTaskInput;

typedef struct TrailBurstEmitterTaskMid {
    u8 pad_00[0x10];
    TrailBurstEmitterTaskInput *input_10;
} TrailBurstEmitterTaskMid;

typedef struct TrailBurstEmitterTaskModel {
    u8 pad_00[8];
    void *data_08;
} TrailBurstEmitterTaskModel;

typedef struct TrailBurstEmitterTaskResource {
    TrailBurstEmitterTaskModel *model_00;
} TrailBurstEmitterTaskResource;

typedef struct TrailBurstEmitterTaskRecordTask {
    u8 pad_000[0x178];
    s32 mode_178;
    u8 pad_17C[0x24];
    u32 field_1A0;
    u8 pad_1A4[0xBC];
    void (*callback_260)(void);
    u8 pad_264[0xB8];
    void (*callback_31C)(void);
} TrailBurstEmitterTaskRecordTask;

typedef struct TrailBurstEmitterTaskOwner {
    u8 pad_000[0x100];
    TrailBurstEmitterTaskResource *resource_100;
    u8 pad_104[0x68];
    u16 field_16C;
    u8 pad_16E[2];
    u16 field_170;
    u16 field_172;
    u8 pad_174[4];
    u16 value_178;
    u8 pad_17A[0x4E];
    TrailBurstEmitterTaskMid *mid_1C8;
    u8 pad_1CC[0xC];
    TrailBurstEmitterTaskRecordTask *record_task_1D8;
    u8 pad_1DC[0x1E];
    s8 pending_1FA;
    s8 active_1FB;
    s16 bursts_1FC;
    u8 pad_1FE[6];
    s16 lead_204;
    s16 burst_206;
    u8 pad_208[0x26];
    u16 wait_22E;
    u16 period_230;
    u16 count_232;
    u16 limit_234;
    u16 slots_236;
    u16 slot_238;
    u8 pad_23A[0x22];
    void *parent_25C;
    void *record_260;
    void *field_264;
    u8 pad_268[4];
    u8 field_26C;
} TrailBurstEmitterTaskOwner;

struct TrailBurstEmitterTaskObject {
    u8 pad_00[0x0C];
    void *field_0C;
    u8 pad_10[8];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 kind_1B;
    u8 pad_1C[8];
    TrailBurstEmitterTaskOwner *owner_24;
};

typedef struct TrailBurstEmitterTaskTiming {
    u8 pad_00[4];
    s32 phase_04;
    u8 pad_08[8];
} TrailBurstEmitterTaskTiming;

extern TrailBurstEmitterTaskTiming party_route;

extern double __fabs(double value);
extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);
extern void trail_particle_child_task(void);
extern void actor_script_state_create(TrailBurstEmitterTaskObject *self);
extern void effect_attach_record_apply(TrailBurstEmitterTaskOwner *owner, void *transform);
extern TrailBurstEmitterTaskResource *object_texture_list(TrailBurstEmitterTaskOwner *owner);
extern void *texture_cache_register_list(void *resource);
extern s32 script_actor_step(TrailBurstEmitterTaskOwner *owner);
extern void attached_actor_pose(TrailBurstEmitterTaskOwner *owner);
extern void effect_object_resolve_placement(TrailBurstEmitterTaskOwner *owner);
extern void slot_list_free(void *slots, u16 count);
extern void *slot_list_allocate(s32 count);
extern double fn_8026216C(double value);
extern TrailBurstEmitterTaskObject *effect_child_spawn(TrailBurstEmitterTaskObject *self, void (*callback)(void), u16 value, TrailBurstEmitterTaskMid *mid);
extern void *arena_allocate_counted_list0(s32 heap, s32 size);
extern s32 slot_list_insert(void *slots, TrailBurstEmitterTaskObject *child, u16 count);
extern void actor_script_state_free(TrailBurstEmitterTaskOwner *owner);
extern void texture_cache_release_list(void *model, int mode);
extern void route_task_release(TrailBurstEmitterTaskObject *self);
extern void effect_particles_run(void *field);

static inline void start_cycle(TrailBurstEmitterTaskOwner *owner)
{
    TrailBurstEmitterTaskInput *input;
    s32 period;
    s32 slots;

    owner->active_1FB = 0;
    owner->pending_1FA = 1;
    owner->count_232 = 0;
    owner->wait_22E = 0;
    owner->limit_234 = owner->mid_1C8->input_10->limit_74 + 1;
    owner->bursts_1FC = 0;
    input = owner->mid_1C8->input_10;
    period = input->period_C0;
    if (period <= 0) {
        period = 1;
    }
    slots = (s32)(f32)fn_8026216C((f32)((input->lead_7C + input->tail_80) + owner->limit_234) / (f32)period) * 2;
    owner->field_264 = slot_list_allocate(slots);
    owner->slots_236 = slots;
}

static inline void spawn_burst(TrailBurstEmitterTaskObject *self)
{
    TrailBurstEmitterTaskObject *child;
    TrailBurstEmitterTaskOwner *source = self->owner_24;
    s32 burst;

    burst = source->mid_1C8->input_10->burst_64;

    if (burst <= 0) {
        burst = 1;
    }
    child = effect_child_spawn(self, trail_particle_child_task, source->value_178, source->mid_1C8);
    child->owner_24->record_260 = arena_allocate_counted_list0(1, burst * 0x4C);
    child->owner_24->slot_238 = slot_list_insert(source->field_264, child, source->slots_236);
    child->owner_24->burst_206 = burst;
    child->owner_24->limit_234 = source->limit_234;
    child->owner_24->lead_204 = source->mid_1C8->input_10->lead_7C;
    if (child->owner_24->lead_204 < 0) {
        child->owner_24->lead_204 = 0;
    }
}

/* Burst emitter task (sibling of model_particle_emitter_task). State 0 waits for input frame
   50, sizes the slot table, registers the record task callbacks and the
   resource, then falls into state 1, which ticks the owner unless the global
   phase is in 500..599. State 2 (re)starts a cycle while "pending", ticks,
   and spawns one burst child per period until the input's burst count (or a
   single burst for period 0) is reached, then waits for all children to end
   before returning to state 1. States 3/0xFF release everything; state 4
   waits for frame 50. The bare "case 5" keeps retail's compare tree. */
void trail_burst_emitter_task(TrailBurstEmitterTaskObject *self)
{
    TrailBurstEmitterTaskOwner *owner = self->owner_24;

    owner->field_172 = 0;
    owner->field_170 = 0;
    if ((self->flags_18 & 0x20) != 0) {
        self->state_19 = 0xFF;
    }
    switch (self->state_19) {
    case 0: {
        TrailBurstEmitterTaskInput *input;
        TrailBurstEmitterTaskRecordTask *task;

        self->kind_1B = 0xFA;
        owner->field_26C = 1;
        if (owner->mid_1C8->input_10->frame_00 < 50) {
            self->state_19 = 4;
            break;
        }
        start_cycle(owner);
        actor_script_state_create(self);
        task = owner->record_task_1D8;
        if (task != 0) {
            task->field_1A0 = 0;
            task->callback_260 = effect_callback0_empty;
            task->callback_31C = particle_emitter_callback13;
        }
        input = owner->mid_1C8->input_10;
        if ((s32)(f32)__fabs((f32)input->mode_44) == 1) {
            effect_attach_record_apply(owner, input->transform_24);
        }
        owner->resource_100 = object_texture_list(owner);
        if (owner->resource_100 != 0) {
            texture_cache_register_list(owner->resource_100);
        }
        self->state_19 = 1;
    }
    case 1: {
        s32 blocked = 0;

        if (party_route.phase_04 >= 500 && party_route.phase_04 < 600) {
            blocked = 1;
        }
        blocked = blocked != 0;
        if (blocked) {
            break;
        }
        script_actor_step(owner);
        break;
    }
    case 2: {
        TrailBurstEmitterTaskRecordTask *task = owner->record_task_1D8;

        if (owner->pending_1FA != 0) {
            TrailBurstEmitterTaskInput *input = owner->mid_1C8->input_10;
            s32 mode = (s32)(f32)__fabs((f32)input->mode_44);

            if (mode == 1) {
                effect_attach_record_apply(owner, input->transform_24);
            } else if (mode == 0 && (task->mode_178 == 1 || task->mode_178 == 3)) {
                if (owner->pending_1FA == 0) {
                    task->mode_178 = 2;
                    attached_actor_pose(owner);
                }
                task->mode_178 = 0;
                owner->field_16C = 0;
            }
            slot_list_free(owner->field_264, owner->slots_236);
            owner->field_264 = 0;
            start_cycle(owner);
            owner->pending_1FA = 0;
            owner->period_230 = owner->mid_1C8->input_10->period_C0;
        }
        script_actor_step(owner);
        effect_object_resolve_placement(owner);
        if (owner->active_1FB != 0) {
            if (owner->count_232 == 0) {
                owner->bursts_1FC = 0;
                owner->wait_22E = owner->period_230;
                owner->pending_1FA = 1;
                self->state_19 = 1;
            }
            break;
        }
        if (owner->wait_22E != 0) {
            owner->wait_22E--;
            break;
        }
        spawn_burst(self);
        owner->bursts_1FC++;
        if ((owner->bursts_1FC >= (s16)owner->mid_1C8->input_10->bursts_C4 &&
             owner->mid_1C8->input_10->bursts_C4 != 0) ||
            (owner->period_230 == 0 && owner->bursts_1FC == 1)) {
            owner->active_1FB = 1;
        } else {
            owner->wait_22E = owner->period_230;
        }
        break;
    }
    case 3:
    case 0xFF:
        actor_script_state_free(owner);
        slot_list_free(owner->field_264, owner->slots_236);
        if (owner->resource_100 != 0 && owner->resource_100->model_00->data_08 != 0) {
            texture_cache_release_list(owner->resource_100, 0);
        }
        owner->field_264 = 0;
        owner->record_260 = 0;
        owner->parent_25C = 0;
        route_task_release(self);
        break;
    case 4:
        if (owner->mid_1C8->input_10->frame_00 >= 50) {
            self->state_19 = 0;
        }
        break;
    case 5:
    default:
        break;
    }
    effect_particles_run(self->field_0C);
}
