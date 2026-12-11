typedef unsigned char u8;
typedef unsigned int u32;

typedef struct MotionLightEffectSetupTask MotionLightEffectSetupTask;
typedef struct MotionLightEffectSetupOwner MotionLightEffectSetupOwner;
typedef struct MotionLightEffectSetupSub MotionLightEffectSetupSub;
typedef struct MotionLightEffectSetupGroup MotionLightEffectSetupGroup;
typedef struct MotionLightEffectSetupGroupData MotionLightEffectSetupGroupData;

struct MotionLightEffectSetupTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a;
    u8 timer_1b;
    u8 pad_1c[0x24 - 0x1c];
    MotionLightEffectSetupOwner *owner_24;
};

struct MotionLightEffectSetupSub {
    u8 pad_000[0x1a0];
    u32 field_1a0;
    u8 pad_1a4[0x260 - 0x1a4];
    void (*callback_260)(void);
    u8 pad_264[0x31c - 0x264];
    void (*callback_31c)(void);
};

struct MotionLightEffectSetupGroupData {
    u8 pad_00[0x48];
    u32 field_48;
};

struct MotionLightEffectSetupGroup {
    u8 pad_00[0x10];
    MotionLightEffectSetupGroupData *data_10;
};

struct MotionLightEffectSetupOwner {
    u8 pad_000[0x18];
    u32 flags_018;
    u8 pad_01c[0x100 - 0x1c];
    void *data_100;
    u8 pad_104[0x1c8 - 0x104];
    MotionLightEffectSetupGroup *group_1c8;
    u8 pad_1cc[0x1d8 - 0x1cc];
    MotionLightEffectSetupSub *sub_1d8;
    u8 pad_1dc[0x1fa - 0x1dc];
    u8 byte_1fa;
    u8 byte_1fb;
    u8 pad_1fc[0x25c - 0x1fc];
    void *data_25c;
    u8 pad_260[0x26c - 0x260];
    u8 byte_26c;
};

extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);
extern void actor_script_state_create(MotionLightEffectSetupTask *task);
extern void *object_texture_list(MotionLightEffectSetupOwner *owner);
extern void texture_cache_register_list(void *resource);
extern void effect_attach_apply_if_fixed(MotionLightEffectSetupOwner *owner);
extern void *arena_allocate_counted_list0(int heap, u32 size);
extern void draw_context_init_default(void *value);

void motion_light_effect_setup(MotionLightEffectSetupTask *task, MotionLightEffectSetupOwner *owner) {
    MotionLightEffectSetupSub *sub;
    void *data;

    task->timer_1b = 0xfa;
    owner->byte_26c = 1;
    actor_script_state_create(task);

    sub = owner->sub_1d8;
    if (sub != 0) {
        sub->field_1a0 = 0;
        sub->callback_260 = effect_callback0_empty;
        sub->callback_31c = particle_emitter_callback13;
    }

    owner->data_100 = object_texture_list(owner);
    if (owner->data_100 != 0) {
        texture_cache_register_list(owner->data_100);
    }

    effect_attach_apply_if_fixed(owner);
    data = arena_allocate_counted_list0(1, 0x28);
    owner->data_25c = data;
    draw_context_init_default(data);
    owner->flags_018 |= 0x1800;

    if (owner->group_1c8->data_10->field_48 != 0) {
        task->owner_24->byte_1fa = 1;
        task->state_19 = 2;
    } else {
        task->owner_24->byte_1fb = 1;
        task->state_19 = 1;
    }
}
