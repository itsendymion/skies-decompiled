typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800AC474Object Fn800AC474Object;
typedef struct Fn800AC474Owner Fn800AC474Owner;

typedef struct Fn800AC474Input {
    u32 frame_00;
    u8 pad_04[0x34];
    u32 value_38;
} Fn800AC474Input;

typedef struct Fn800AC474Mid {
    u8 pad_00[0x10];
    Fn800AC474Input *input_10;
} Fn800AC474Mid;

typedef struct Fn800AC474Record {
    Fn800AC474Object *self_00;
    u32 value_04;
    void *resource_08;
    void *entry_0C;
    void *entry_10;
    s32 field_14;
    s32 index_18;
    s32 field_1C;
    f32 x_20;
    f32 y_24;
} Fn800AC474Record;

typedef struct Fn800AC474RecordTask {
    u8 pad_000[0x1A0];
    u32 field_1A0;
} Fn800AC474RecordTask;

struct Fn800AC474Owner {
    u8 pad_000[0x50];
    f32 x_50;
    f32 y_54;
    u8 pad_058[0x170 - 0x58];
    u16 field_170;
    u16 field_172;
    u8 pad_174[4];
    u16 value_178;
    u8 pad_17A[0x1C8 - 0x17A];
    Fn800AC474Mid *mid_1C8;
    u8 pad_1CC[0x0C];
    Fn800AC474RecordTask *record_task_1D8;
    u8 pad_1DC[0x1E];
    s8 pending_1FA;
    s8 active_1FB;
    s16 delay_1FC;
    u8 pad_1FE[0x1E];
    u8 field_21C;
    u8 pad_21D[0x15];
    u16 count_232;
    u8 pad_234[0x28];
    Fn800AC474Object *child_25C;
    Fn800AC474Record *record_260;
    void *field_264;
    u8 pad_268[4];
    u8 field_26C;
};

struct Fn800AC474Object {
    u8 pad_00[0x0C];
    void *field_0C;
    u8 pad_10[8];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 kind_1B;
    u8 pad_1C[8];
    Fn800AC474Owner *owner_24;
};

typedef struct Fn800AC474Global {
    u8 pad_00[0x18];
    s32 state_18;
} Fn800AC474Global;

extern Fn800AC474Global main_mode_states;

extern void actor_script_state_create(Fn800AC474Object *self);
extern void script_handler_install(Fn800AC474Owner *owner, s32 slot, void (*callback)(void));
extern void effect_callback0_empty(void);
extern void emitter_inner_start(void);
extern void effect_object_resolve_placement(Fn800AC474Owner *owner);
extern s32 script_actor_step(Fn800AC474Owner *owner);
extern void actor_script_state_free(Fn800AC474Owner *owner);
extern void route_task_release(Fn800AC474Object *self);
extern Fn800AC474Object *effect_child_spawn(Fn800AC474Object *self, void (*callback)(void), u16 value, Fn800AC474Mid *mid);
extern void geometry_particle_child_task(void);
extern void *arena_allocate_counted_list0(s32 heap, s32 size);
extern void *object_texture_list(Fn800AC474Owner *owner);
extern void *effect_param_pairs_count(Fn800AC474Owner *owner, s32 type);
extern void *effect_parameter_address(Fn800AC474Owner *owner, s32 type);
extern s32 pair_table_second_word(void *entry, s32 field, void *other);
extern void effect_particles_run(void *field);

static inline void setup_record(Fn800AC474Object *self, Fn800AC474Object *child) {
    Fn800AC474Record *record;
    Fn800AC474Owner *owner;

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

void geometry_particle_emitter_task(Fn800AC474Object *self) {
    Fn800AC474Owner *owner = self->owner_24;
    Fn800AC474Object *child;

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
