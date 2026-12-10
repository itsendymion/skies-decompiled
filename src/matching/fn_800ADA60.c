typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800ADA60Object Fn800ADA60Object;
typedef struct Fn800ADA60Owner Fn800ADA60Owner;

typedef struct Fn800ADA60Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn800ADA60Vec3;

typedef struct Fn800ADA60Input {
    u32 frame_00;
    u8 pad_04[0x14];
    u32 flags_18;
    u8 pad_1C[0x50];
    u32 delay_6C;
} Fn800ADA60Input;

typedef struct Fn800ADA60Mid {
    u8 pad_00[0x10];
    Fn800ADA60Input *input_10;
} Fn800ADA60Mid;

typedef struct Fn800ADA60Entry {
    Fn800ADA60Vec3 offset_00;
    u8 pad_0C[4];
    s32 timer_10;
    u8 pad_14[4];
} Fn800ADA60Entry;

typedef struct Fn800ADA60Record {
    u8 pad_00[4];
    void *origin_04;
    void *target_08;
} Fn800ADA60Record;

typedef struct Fn800ADA60RecordTask {
    u8 pad_000[0x1A0];
    u32 field_1A0;
} Fn800ADA60RecordTask;

struct Fn800ADA60Owner {
    u8 pad_000[0x38];
    Fn800ADA60Vec3 position_38;
    u32 rotation_44;
    u32 rotation_48;
    u32 rotation_4C;
    u8 pad_050[0x120];
    u16 field_170;
    u16 field_172;
    u8 pad_174[2];
    u16 field_176;
    u16 value_178;
    u8 pad_17A[0x4E];
    Fn800ADA60Mid *mid_1C8;
    u8 pad_1CC[0x0C];
    Fn800ADA60RecordTask *record_task_1D8;
    u8 pad_1DC[0x1E];
    s8 pending_1FA;
    s8 active_1FB;
    s16 delay_1FC;
    u8 pad_1FE[0x0E];
    Fn800ADA60Vec3 target_20C;
    u8 pad_218[0x14];
    u16 count_22C;
    u16 timer_22E;
    u16 spread_230;
    u16 count_232;
    u8 pad_234[0x18];
    Fn800ADA60Vec3 origin_24C;
    f32 radius_258;
    Fn800ADA60Entry *entries_25C;
    Fn800ADA60Record *record_260;
    void *field_264;
    u8 pad_268[4];
    u8 field_26C;
};

struct Fn800ADA60Object {
    u8 pad_00[0x0C];
    void *field_0C;
    u8 pad_10[8];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 kind_1B;
    u8 pad_1C[8];
    Fn800ADA60Owner *owner_24;
};

typedef struct Fn800ADA60Global {
    u8 pad_00[0x18];
    s32 state_18;
} Fn800ADA60Global;

extern Fn800ADA60Global main_mode_states;

extern void *arena_allocate_counted_list0(s32 heap, s32 size);
extern void particle_burst_emitter_setup(Fn800ADA60Owner *owner, Fn800ADA60Record *record);
extern void actor_script_state_create(Fn800ADA60Object *self);
extern void script_handler_install(Fn800ADA60Owner *owner, s32 slot, void (*callback)(void));
extern void particle_burst_spawn_children(void);
extern void particle_burst_callback13(void);
extern s32 script_actor_step(Fn800ADA60Owner *owner);
extern s32 game_rand(void);
extern Fn800ADA60Object *effect_child_spawn(Fn800ADA60Object *self, void (*callback)(void), u16 value, Fn800ADA60Mid *mid);
extern void particle_burst_child_task(void);
extern void particle_burst_state_copy_jittered(Fn800ADA60Record *src, Fn800ADA60Record *dst);
extern void point_push_from_origin(Fn800ADA60Vec3 *point, Fn800ADA60Vec3 *origin, f32 distance);
extern void actor_script_state_free(Fn800ADA60Owner *owner);
extern void arena_free_list0(void *resource);
extern void route_task_release(Fn800ADA60Object *self);
extern void effect_particles_run(void *field);

static inline void fn_800ADA60_spawn(Fn800ADA60Object *self, Fn800ADA60Owner *owner, Fn800ADA60Entry *entry, Fn800ADA60Record *record)
{
    u32 rotation_z;
    u32 rotation_y;
    u32 rotation_x;
    Fn800ADA60Object *child;
    f32 z;
    f32 y;
    f32 x;

    x = owner->position_38.x;
    y = owner->position_38.y;
    z = owner->position_38.z;
    rotation_x = owner->rotation_44;
    rotation_y = owner->rotation_48;
    rotation_z = owner->rotation_4C;
    child = effect_child_spawn(self, particle_burst_child_task, owner->value_178, owner->mid_1C8);
    child->owner_24->record_260 = arena_allocate_counted_list0(1, 0x7C);
    particle_burst_state_copy_jittered(record, child->owner_24->record_260);
    child->owner_24->position_38.x = owner->position_38.x + entry->offset_00.x;
    child->owner_24->position_38.y = owner->position_38.y + entry->offset_00.y;
    child->owner_24->position_38.z = owner->position_38.z + entry->offset_00.z;
    record->origin_04 = &owner->origin_24C;
    record->target_08 = &owner->target_20C;
    point_push_from_origin(&child->owner_24->position_38, record->origin_04, owner->radius_258 * (0.000030517578f * (f32)game_rand()));
    child->owner_24->entries_25C = (Fn800ADA60Entry *)self;
    if (owner->mid_1C8->input_10->flags_18 & 0x80000) {
        child->owner_24->field_176 = child->owner_24->mid_1C8->input_10->flags_18;
    }
    entry->timer_10 = owner->timer_22E;
    owner->position_38.x = x;
    owner->position_38.y = y;
    owner->position_38.z = z;
    owner->rotation_44 = rotation_x;
    owner->rotation_48 = rotation_y;
    owner->rotation_4C = rotation_z;
}

void particle_burst_emitter_task(Fn800ADA60Object *self)
{
    Fn800ADA60Owner *owner = self->owner_24;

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
        Fn800ADA60Record *record;
        self->kind_1B = 0xFA;
        owner->field_26C = 1;
        if (owner->mid_1C8->input_10->frame_00 < 0x1C) {
            self->state_19 = 4;
            break;
        }
        record = arena_allocate_counted_list0(1, 0x7C);
        particle_burst_emitter_setup(owner, record);
        owner->record_260 = record;
        actor_script_state_create(self);
        script_handler_install(owner, 0, particle_burst_spawn_children);
        script_handler_install(owner, 0xD, particle_burst_callback13);
        if (owner->record_task_1D8 != 0) {
            owner->record_task_1D8->field_1A0 = 0;
        }
        self->state_19 = 1;
        /* fallthrough */
    }
    case 1:
        if (script_actor_step(owner) == 0) {
            owner->active_1FB = 0;
        }
        break;
    case 2: {
        Fn800ADA60Entry *entry = owner->entries_25C;
        Fn800ADA60Record *record = owner->record_260;
        if (owner->delay_1FC > 0) {
            owner->delay_1FC--;
        } else if (owner->delay_1FC == 0) {
            s32 i;
            s32 delay;
            if (owner->count_232 != 0) {
                break;
            }
            for (i = 0; i < owner->count_22C; entry++, i++) {
                if (i == 0) {
                    entry->timer_10 = 0;
                } else {
                    entry->timer_10 = (s32)((f32)owner->spread_230 * (0.000030517578f * (f32)game_rand()));
                }
            }
            delay = owner->mid_1C8->input_10->delay_6C != 0 ? owner->mid_1C8->input_10->delay_6C : -1;
            owner->delay_1FC = delay;
            owner->active_1FB = 1;
            owner->pending_1FA = 1;
            self->state_19 = 1;
            break;
        }
        if (script_actor_step(owner) == 0) {
            s32 i;

            for (i = 0; i < owner->count_22C; i++) {
                if (entry[i].timer_10 == 0) {
                    fn_800ADA60_spawn(self, owner, &entry[i], record);
                } else {
                    entry[i].timer_10--;
                }
            }
        }
        break;
    }
    case 3:
    case 0xFF: {
        Fn800ADA60Record *record;
        actor_script_state_free(owner);
        record = owner->record_260;
        if (owner->entries_25C != 0) {
            arena_free_list0(owner->entries_25C);
        }
        if (record != 0) {
            arena_free_list0(record);
        }
        owner->field_264 = 0;
        owner->record_260 = 0;
        owner->entries_25C = 0;
        route_task_release(self);
        break;
    }
    case 4:
        if (owner->mid_1C8->input_10->frame_00 >= 0x1C) {
            self->state_19 = 0;
        }
        break;
    case 0xFE:
        break;
    }
    effect_particles_run(self->field_0C);
}
