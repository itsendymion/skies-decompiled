typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct GeometryParticleEmitterTaskObject GeometryParticleEmitterTaskObject;
typedef struct GeometryParticleEmitterTaskOwner GeometryParticleEmitterTaskOwner;

typedef struct GeometryParticleEmitterTaskInput {
    u32 frame_00;
    u8 pad_04[0x34];
    u32 value_38;
} GeometryParticleEmitterTaskInput;

typedef struct GeometryParticleEmitterTaskMid {
    u8 pad_00[0x10];
    GeometryParticleEmitterTaskInput *input_10;
} GeometryParticleEmitterTaskMid;

typedef struct GeometryParticleEmitterTaskRecord {
    GeometryParticleEmitterTaskObject *self_00;
    u32 value_04;
    void *resource_08;
    void *entry_0C;
    void *entry_10;
    s32 field_14;
    s32 index_18;
    s32 field_1C;
    f32 x_20;
    f32 y_24;
} GeometryParticleEmitterTaskRecord;

typedef struct GeometryParticleEmitterTaskRecordTask {
    u8 pad_000[0x1A0];
    u32 field_1A0;
} GeometryParticleEmitterTaskRecordTask;

struct GeometryParticleEmitterTaskOwner {
    u8 pad_000[0x50];
    f32 x_50;
    f32 y_54;
    u8 pad_058[0x170 - 0x58];
    u16 field_170;
    u16 field_172;
    u8 pad_174[4];
    u16 value_178;
    u8 pad_17A[0x1C8 - 0x17A];
    GeometryParticleEmitterTaskMid *mid_1C8;
    u8 pad_1CC[0x0C];
    GeometryParticleEmitterTaskRecordTask *record_task_1D8;
    u8 pad_1DC[0x1E];
    s8 pending_1FA;
    s8 active_1FB;
    s16 delay_1FC;
    u8 pad_1FE[0x1E];
    u8 field_21C;
    u8 pad_21D[0x15];
    u16 count_232;
    u8 pad_234[0x28];
    GeometryParticleEmitterTaskObject *child_25C;
    GeometryParticleEmitterTaskRecord *record_260;
    void *field_264;
    u8 pad_268[4];
    u8 field_26C;
};

struct GeometryParticleEmitterTaskObject {
    u8 pad_00[0x0C];
    void *field_0C;
    u8 pad_10[8];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 kind_1B;
    u8 pad_1C[8];
    GeometryParticleEmitterTaskOwner *owner_24;
};

typedef struct GeometryParticleEmitterTaskGlobal {
    u8 pad_00[0x18];
    s32 state_18;
} GeometryParticleEmitterTaskGlobal;

extern GeometryParticleEmitterTaskGlobal main_mode_states;

extern void actor_script_state_create(GeometryParticleEmitterTaskObject *self);
extern void script_handler_install(GeometryParticleEmitterTaskOwner *owner, s32 slot, void (*callback)(void));
extern void effect_callback0_empty(void);
extern void emitter_inner_start(void);
extern void effect_object_resolve_placement(GeometryParticleEmitterTaskOwner *owner);
extern s32 script_actor_step(GeometryParticleEmitterTaskOwner *owner);
extern void actor_script_state_free(GeometryParticleEmitterTaskOwner *owner);
extern void route_task_release(GeometryParticleEmitterTaskObject *self);
extern GeometryParticleEmitterTaskObject *effect_child_spawn(GeometryParticleEmitterTaskObject *self, void (*callback)(void), u16 value, GeometryParticleEmitterTaskMid *mid);
extern void geometry_particle_child_task(void);
extern void *arena_allocate_counted_list0(s32 heap, s32 size);
extern void *object_texture_list(GeometryParticleEmitterTaskOwner *owner);
extern void *effect_param_pairs_count(GeometryParticleEmitterTaskOwner *owner, s32 type);
extern void *effect_parameter_address(GeometryParticleEmitterTaskOwner *owner, s32 type);
extern s32 pair_table_second_word(void *entry, s32 field, void *other);
extern void effect_particles_run(void *field);

static inline void setup_record(GeometryParticleEmitterTaskObject *self, GeometryParticleEmitterTaskObject *child) {
    GeometryParticleEmitterTaskRecord *record;
    GeometryParticleEmitterTaskOwner *owner;

    owner = self->owner_24;
    record = child->owner_24->record_260;

    if (owner != 0 && record != 0) {
        record->self_00 = self;
        record->value_04 = owner->mid_1C8->input_10->value_38;
        record->resource_08 = object_texture_list(owner);
        record->entry_0C = effect_param_pairs_count(owner, 0x2F);
        record->entry_10 = effect_parameter_address(owner, 0x2F);
        record->field_1C = 0;
        record->field_14 = 0;
        record->index_18 = pair_table_second_word(record->entry_10, record->field_1C, record->entry_0C) + 1;
        record->x_20 = owner->x_50;
        record->y_24 = owner->y_54;
    }
}

void geometry_particle_emitter_task(GeometryParticleEmitterTaskObject *self) {
    GeometryParticleEmitterTaskOwner *owner = self->owner_24;
    GeometryParticleEmitterTaskObject *child;

    owner->field_172 = 0;
    owner->field_170 = 0;
    if ((self->flags_18 & 0x20) != 0) {
        self->state_19 = 0xFF;
    }
    if (main_mode_states.state_18 == 0xF) {
        self->state_19 = 0xFF;
    }

    switch (self->state_19) {
    case 0:
        self->kind_1B = 0xFA;
        owner->field_26C = 1;
        owner->active_1FB = 0;
        owner->pending_1FA = 1;
        owner->count_232 = 0;
        owner->field_21C = 0;
        owner->delay_1FC = 0;
        actor_script_state_create(self);
        script_handler_install(owner, 0, effect_callback0_empty);
        script_handler_install(owner, 0xD, emitter_inner_start);
        if (owner->record_task_1D8 != 0) {
            owner->record_task_1D8->field_1A0 = 0;
        }
        self->state_19 = 1;
        /* fallthrough */
    case 1:
        effect_object_resolve_placement(owner);
        if (script_actor_step(owner) == 0) {
            owner->active_1FB = 0;
        }
        break;
    case 2:
        effect_object_resolve_placement(owner);
        if (owner->pending_1FA == 1) {
            child = effect_child_spawn(self, geometry_particle_child_task, owner->value_178, owner->mid_1C8);
            child->owner_24->record_260 = arena_allocate_counted_list0(1, 0x2C);
            child->owner_24->child_25C = self;
            setup_record(self, child);
            owner->child_25C = child;
            owner->pending_1FA = 0;
            owner->count_232++;
        }
        if (owner->count_232 == 0) {
            owner->active_1FB = 1;
            owner->pending_1FA = 1;
            self->state_19 = 1;
        } else {
            script_actor_step(owner);
            effect_object_resolve_placement(owner);
        }
        break;
    case 3:
    case 0xFF:
        actor_script_state_free(owner);
        owner->field_264 = 0;
        owner->record_260 = 0;
        owner->child_25C = 0;
        route_task_release(self);
        break;
    case 4:
        if (owner->mid_1C8->input_10->frame_00 >= 0x30) {
            self->state_19 = 0;
        }
        break;
    case 0xFE:
        break;
    }
    effect_particles_run(self->field_0C);
}
