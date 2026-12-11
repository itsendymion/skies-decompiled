typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SparkTrailEmitterTaskTask SparkTrailEmitterTaskTask;
typedef struct SparkTrailEmitterTaskOwner SparkTrailEmitterTaskOwner;
typedef struct SparkTrailEmitterTaskSettings SparkTrailEmitterTaskSettings;
typedef struct SparkTrailEmitterTaskContext SparkTrailEmitterTaskContext;
typedef struct SparkTrailEmitterTaskSub SparkTrailEmitterTaskSub;

struct SparkTrailEmitterTaskTask {
    u8 pad_00[0x0c];
    void *nodes_0c;
    u8 pad_10[0x08];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a;
    u8 timer_1b;
    u8 pad_1c[0x24 - 0x1c];
    SparkTrailEmitterTaskOwner *owner_24;
};

struct SparkTrailEmitterTaskSettings {
    u32 frame_00;
    u8 pad_04[0x44 - 0x04];
    s32 value_44;
    u8 pad_48[0x0c];
    u32 value_54;
    u32 value_58;
    u32 value_5c;
    u8 pad_60[0x14];
    s32 value_74;
    u32 value_78;
};

struct SparkTrailEmitterTaskContext {
    u8 pad_00[0x10];
    SparkTrailEmitterTaskSettings *settings_10;
};

struct SparkTrailEmitterTaskSub {
    u8 pad_000[0x178];
    s32 state_178;
    u8 pad_17c[0x24];
    s32 field_1a0;
    u8 pad_1a4[0xBC];
    void (*callback_260)(void);
    u8 pad_264[0xB8];
    void (*callback_31c)(void);
};

struct SparkTrailEmitterTaskOwner {
    u8 pad_000[0x16c];
    u16 field_16c;
    u8 pad_16e[0x170 - 0x16e];
    u16 field_170;
    u16 field_172;
    u8 pad_174[0x1c8 - 0x174];
    SparkTrailEmitterTaskContext *context_1c8;
    u8 pad_1cc[0x0c];
    SparkTrailEmitterTaskSub *sub_1d8;
    u8 pad_1dc[0x1fa - 0x1dc];
    s8 pending_1fa;
    s8 active_1fb;
    s16 delay_1fc;
    u8 pad_1fe[0x22e - 0x1fe];
    u16 timer_22e;
    u16 field_230;
    u16 field_232;
    u16 field_234;
    u16 count_236;
    u8 pad_238[0x24];
    void *field_25c;
    void *field_260;
    void *field_264;
    u8 pad_268[4];
    u8 field_26c;
};

typedef struct SparkTrailEmitterTaskGlobal {
    u8 pad_00[0x18];
    s32 state_18;
} SparkTrailEmitterTaskGlobal;

typedef struct SparkTrailEmitterTaskMenu {
    s32 previous_00;
    s32 value_04;
} SparkTrailEmitterTaskMenu;

extern SparkTrailEmitterTaskGlobal main_mode_states;
extern u8 party_route[];

extern double __fabs(double value);
extern double fn_8026216C(double value);
extern void *slot_list_allocate(s32 count);
extern void actor_script_state_create(SparkTrailEmitterTaskTask *task);
extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);
extern void effect_attach_record_apply(SparkTrailEmitterTaskOwner *owner, void *record);
extern s32 script_actor_step(SparkTrailEmitterTaskOwner *owner);
extern void slot_list_free(void *list, u16 count);
extern void attached_actor_pose(void *record);
extern void effect_object_resolve_placement(SparkTrailEmitterTaskOwner *owner);
extern void spark_trail_child_acquire(SparkTrailEmitterTaskTask *task);
extern void actor_script_state_free(SparkTrailEmitterTaskOwner *owner);
extern void route_task_release(SparkTrailEmitterTaskTask *task);
extern void effect_particles_run(void *nodes);

static inline void reset_slots(SparkTrailEmitterTaskOwner *owner)
{
    s32 period;
    s32 count;
    SparkTrailEmitterTaskSettings *settings;

    owner->active_1fb = 0;
    owner->pending_1fa = 1;
    owner->field_232 = 0;
    owner->timer_22e = 0;
    owner->field_234 = owner->context_1c8->settings_10->value_54 + 2;
    owner->delay_1fc = 0;
    settings = owner->context_1c8->settings_10;
    period = settings->value_74;
    if (period <= 0)
        period = 1;
    count = (s32)(f32)fn_8026216C((f32)((settings->value_58 + settings->value_5c) + owner->field_234) /
                                  (f32)period) *
            2;
    owner->field_264 = slot_list_allocate(count);
    owner->count_236 = count;
}

static inline int in_menu_range(void)
{
    int found;
    SparkTrailEmitterTaskMenu *menu;

    found = 0;
    menu = (SparkTrailEmitterTaskMenu *)party_route;
    if (menu->value_04 >= 500 && menu->value_04 < 600)
        found = 1;
    return found ? 1 : 0;
}

void spark_trail_emitter_task(SparkTrailEmitterTaskTask *self)
{
    SparkTrailEmitterTaskSub *sub;
    SparkTrailEmitterTaskOwner *owner;

    owner = self->owner_24;
    owner->field_172 = 0;
    owner->field_170 = 0;
    if ((self->flags_18 & 0x20) != 0)
        self->state_19 = 0xFF;
    if (main_mode_states.state_18 == 0xF)
        self->state_19 = 0xFF;

    switch (self->state_19) {
    case 0: {
        SparkTrailEmitterTaskSettings *settings;
        self->timer_1b = 0xFA;
        owner->field_26c = 1;
        if (owner->context_1c8->settings_10->frame_00 < 32) {
            self->state_19 = 4;
            break;
        }
        reset_slots(owner);
        actor_script_state_create(self);
        sub = owner->sub_1d8;
        if (sub != 0) {
            sub->field_1a0 = 0;
            sub->callback_260 = effect_callback0_empty;
            sub->callback_31c = particle_emitter_callback13;
        }
        settings = owner->context_1c8->settings_10;
        if ((s32)(f32)__fabs((f32)settings->value_44) == 1)
            effect_attach_record_apply(owner, (u8 *)settings + 0x24);
        self->state_19 = 1;
        /* fallthrough */
    }
    case 1:
        if (!in_menu_range())
            script_actor_step(owner);
        if (owner->active_1fb != 0)
            owner->active_1fb = 0;
        break;
    case 2: {
        sub = owner->sub_1d8;
        if (owner->pending_1fa != 0) {
            SparkTrailEmitterTaskSettings *settings;
            s32 mode;
            settings = owner->context_1c8->settings_10;
            if ((s32)(f32)__fabs((f32)settings->value_44) == 1)
                effect_attach_record_apply(owner, (u8 *)settings + 0x24);
            slot_list_free(owner->field_264, owner->count_236);
            settings = owner->context_1c8->settings_10;
            mode = (s32)(f32)__fabs((f32)settings->value_44);
            if (mode == 1) {
                effect_attach_record_apply(owner, (u8 *)settings + 0x24);
            } else if (mode == 0 && (sub->state_178 == 1 || sub->state_178 == 3)) {
                if (owner->pending_1fa == 0) {
                    sub->state_178 = 2;
                    attached_actor_pose(owner);
                }
                sub->state_178 = 0;
                owner->field_16c = 0;
            }
            reset_slots(owner);
            owner->field_230 = owner->context_1c8->settings_10->value_74;
            owner->pending_1fa = 0;
        }
        script_actor_step(owner);
        effect_object_resolve_placement(owner);
        if (owner->active_1fb != 0) {
            if (owner->field_232 == 0) {
                owner->delay_1fc = 0;
                owner->timer_22e = owner->field_230;
                owner->pending_1fa = 1;
                self->state_19 = 1;
            }
        } else if (owner->timer_22e != 0) {
            owner->timer_22e--;
        } else {
            u32 limit;
            spark_trail_child_acquire(self);
            owner->delay_1fc++;
            limit = owner->context_1c8->settings_10->value_78;
            if ((owner->delay_1fc >= (s16)limit && limit != 0) ||
                (owner->field_230 == 0 && owner->delay_1fc == 1)) {
                owner->active_1fb = 1;
            } else {
                owner->timer_22e = owner->field_230;
            }
        }
        break;
    }
    case 3:
    case 0xFF:
        actor_script_state_free(owner);
        slot_list_free(owner->field_264, owner->count_236);
        owner->field_264 = 0;
        owner->field_260 = 0;
        owner->field_25c = 0;
        route_task_release(self);
        break;
    case 4:
        if (owner->context_1c8->settings_10->frame_00 >= 32)
            self->state_19 = 0;
        break;
    case 5:
    default:
        break;
    }
    effect_particles_run(self->nodes_0c);
}
