typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ModelParticleEmitterTaskObject ModelParticleEmitterTaskObject;
typedef struct ModelParticleEmitterTaskOwner ModelParticleEmitterTaskOwner;

typedef struct ModelParticleEmitterTaskInput {
    u32 frame_00;
    u8 pad_04[0x0C];
    s32 flags_10;
    u8 pad_14[4];
    u32 flags_18;
    u8 pad_1C[8];
    u8 transform_24[0x20];
    s32 mode_44;
    u8 pad_48[0x14];
    u32 value_5C;
    u8 pad_60[0x70];
    f32 sound_D0;
} ModelParticleEmitterTaskInput;

typedef struct ModelParticleEmitterTaskMid {
    u8 pad_00[0x10];
    ModelParticleEmitterTaskInput *input_10;
} ModelParticleEmitterTaskMid;

typedef struct ModelParticleEmitterTaskRecord {
    ModelParticleEmitterTaskObject *self_00;
    u32 value_04;
    void *resource_08;
    void *entry_0C;
    void *entry_10;
    s32 field_14;
    s32 index_18;
    s32 field_1C;
    f32 x_20;
    f32 y_24;
} ModelParticleEmitterTaskRecord;

typedef struct ModelParticleEmitterTaskRecordTask {
    u8 pad_000[0x178];
    s32 mode_178;
    u8 pad_17C[0x24];
    u32 field_1A0;
} ModelParticleEmitterTaskRecordTask;

struct ModelParticleEmitterTaskOwner {
    u8 pad_000[0x50];
    f32 x_50;
    f32 y_54;
    u8 pad_058[0x16C - 0x58];
    u16 field_16C;
    u8 pad_16E[2];
    u16 field_170;
    u16 field_172;
    u8 pad_174[2];
    u16 field_176;
    u16 value_178;
    u8 pad_17A[0x1C8 - 0x17A];
    ModelParticleEmitterTaskMid *mid_1C8;
    u8 pad_1CC[0x0C];
    ModelParticleEmitterTaskRecordTask *record_task_1D8;
    u8 pad_1DC[0x1E];
    s8 pending_1FA;
    s8 active_1FB;
    s16 delay_1FC;
    u8 pad_1FE[0x1E];
    u8 field_21C;
    u8 pad_21D[0x15];
    u16 count_232;
    u8 pad_234[2];
    u16 slots_236;
    u16 slot_238;
    u8 pad_23A[0x22];
    void *resource_25C;
    ModelParticleEmitterTaskRecord *record_260;
    void *field_264;
    u8 pad_268[4];
    u8 field_26C;
};

struct ModelParticleEmitterTaskObject {
    u8 pad_00[0x0C];
    void *field_0C;
    u8 pad_10[8];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 kind_1B;
    u8 pad_1C[4];
    f32 priority_20;
    ModelParticleEmitterTaskOwner *owner_24;
};

typedef struct ModelParticleEmitterTaskGlobal {
    u8 pad_00[0x18];
    s32 state_18;
} ModelParticleEmitterTaskGlobal;

extern ModelParticleEmitterTaskGlobal main_mode_states;

extern void actor_script_state_create(ModelParticleEmitterTaskObject *self);
extern void script_handler_install(ModelParticleEmitterTaskOwner *owner, s32 slot, void (*callback)(void));
extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);
extern void effect_object_resolve_placement(ModelParticleEmitterTaskOwner *owner);
extern s32 script_actor_step(ModelParticleEmitterTaskOwner *owner);
extern void actor_script_state_free(ModelParticleEmitterTaskOwner *owner);
extern void route_task_release(ModelParticleEmitterTaskObject *self);
extern ModelParticleEmitterTaskObject *effect_child_spawn(ModelParticleEmitterTaskObject *self, void (*callback)(void), u16 value, ModelParticleEmitterTaskMid *mid);
extern void particle_effect_task(void);
extern void *arena_allocate_counted_list0(s32 heap, s32 size);
extern void *object_texture_list(ModelParticleEmitterTaskOwner *owner);
extern void *effect_param_pairs_count(ModelParticleEmitterTaskOwner *owner, s32 type);
extern void *effect_parameter_address(ModelParticleEmitterTaskOwner *owner, s32 type);
extern s32 pair_table_second_word(void *entry, s32 field, void *other);
extern void effect_particles_run(void *field);

static inline void setup_record(ModelParticleEmitterTaskObject *self, ModelParticleEmitterTaskRecord *record) {
    ModelParticleEmitterTaskOwner *owner;

    owner = self->owner_24;

    if (owner != 0 && record != 0) {
        record->self_00 = self;
        record->value_04 = owner->mid_1C8->input_10->value_5C;
        record->resource_08 = object_texture_list(owner);
        record->entry_0C = effect_param_pairs_count(owner, 0x35);
        record->entry_10 = effect_parameter_address(owner, 0x35);
        record->field_1C = 0;
        record->field_14 = 0;
        record->index_18 = pair_table_second_word(record->entry_10, record->field_1C, record->entry_0C) + 1;
        record->x_20 = owner->x_50;
        record->y_24 = owner->y_54;
    }
}

extern double __fabs(double value);
extern const f32 lbl_80348E58;
extern void effect_owner_reset_spawn(ModelParticleEmitterTaskOwner *owner);
extern void effect_attach_record_apply(ModelParticleEmitterTaskOwner *owner, void *transform);
extern void attached_actor_pose(ModelParticleEmitterTaskOwner *owner);
extern void slot_list_free(void *slots, u16 count);
extern s32 slot_list_insert(void *slots, ModelParticleEmitterTaskObject *child, u16 count);
extern void *route_chain_list_word(ModelParticleEmitterTaskOwner *owner, s32 index);
extern void actor_route_animation(s32 index, ModelParticleEmitterTaskOwner *owner, f32 value);
extern void route_object_refresh_chain_word(s32 index, ModelParticleEmitterTaskOwner *owner);
extern void texcoord_table_free(void *resource);

void model_particle_emitter_task(ModelParticleEmitterTaskObject *self)
{
    ModelParticleEmitterTaskOwner *owner = self->owner_24;
    ModelParticleEmitterTaskObject *child;

    owner->field_172 = 0;
    owner->field_170 = 0;
    if ((self->flags_18 & 0x20) != 0) {
        self->state_19 = 0xFF;
    }
    if (main_mode_states.state_18 == 0xF) {
        self->state_19 = 0xFF;
    }
    switch (self->state_19) {
    case 0: {
        ModelParticleEmitterTaskInput *input;
        self->kind_1B = 0xFA;
        owner->field_26C = 1;
        effect_owner_reset_spawn(owner);
        actor_script_state_create(self);
        script_handler_install(owner, 0, effect_callback0_empty);
        script_handler_install(owner, 0xD, particle_emitter_callback13);
        if (owner->record_task_1D8 != 0) {
            owner->record_task_1D8->field_1A0 = 0;
        }
        input = owner->mid_1C8->input_10;
        if ((s32)(f32)__fabs((f32)input->mode_44) == 1) {
            effect_attach_record_apply(owner, input->transform_24);
        }
        self->state_19 = 1;
        /* fallthrough */
    }
    case 1:
        if (owner->field_264 != 0) {
            f32 sound;
            slot_list_free(owner->field_264, owner->slots_236);
            owner->field_264 = 0;
            sound = owner->mid_1C8->input_10->sound_D0;
            if (route_chain_list_word(owner, 0) != 0) {
                actor_route_animation(0, owner, sound);
            }
            if (route_chain_list_word(owner, 1) != 0) {
                route_object_refresh_chain_word(1, owner);
            }
        }
        if (owner->resource_25C != 0) {
            texcoord_table_free(owner->resource_25C);
            owner->resource_25C = 0;
        }
        script_actor_step(owner);
        break;
    case 2: {
        ModelParticleEmitterTaskInput *input = owner->mid_1C8->input_10;
        ModelParticleEmitterTaskRecordTask *task = owner->record_task_1D8;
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
        script_actor_step(owner);
        effect_object_resolve_placement(owner);
        if (owner->pending_1FA == 1) {
            ModelParticleEmitterTaskRecord *record;
            s32 flags;
            effect_owner_reset_spawn(owner);
            child = effect_child_spawn(self, particle_effect_task, owner->value_178, owner->mid_1C8);
            child->owner_24->record_260 = arena_allocate_counted_list0(1, 0x2C);
            child->owner_24->resource_25C = self;
            record = child->owner_24->record_260;
            child->owner_24->slot_238 = slot_list_insert(owner->field_264, child, owner->slots_236);
            setup_record(self, record);
            owner->pending_1FA = 0;
            owner->count_232++;
            child->owner_24->field_176 = child->owner_24->mid_1C8->input_10->flags_18;
            input = owner->mid_1C8->input_10;
            if ((s32)input->frame_00 > 3) {
                flags = input->flags_10;
            } else {
                flags = 0;
            }
            if (flags >= 0) {
                child->priority_20 = lbl_80348E58;
            }
        }
        if (owner->count_232 == 0) {
            owner->active_1FB = 1;
            owner->pending_1FA = 1;
            self->state_19 = 1;
        }
        break;
    }
    case 3:
    case 0xFF:
        actor_script_state_free(owner);
        slot_list_free(owner->field_264, owner->slots_236);
        if (owner->resource_25C != 0) {
            texcoord_table_free(owner->resource_25C);
        }
        owner->field_264 = 0;
        owner->record_260 = 0;
        owner->resource_25C = 0;
        route_task_release(self);
        break;
    case 4:
        if (owner->mid_1C8->input_10->frame_00 >= 0x36) {
            self->state_19 = 0;
        }
        break;
    case 0xFE:
        break;
    }
    effect_particles_run(self->field_0C);
}
