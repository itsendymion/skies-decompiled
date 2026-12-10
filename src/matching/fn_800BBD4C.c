typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800BBD4CTask Fn800BBD4CTask;
typedef struct Fn800BBD4COwner Fn800BBD4COwner;
typedef struct Fn800BBD4CSub Fn800BBD4CSub;
typedef struct Fn800BBD4CGroup Fn800BBD4CGroup;
typedef struct Fn800BBD4CGroupData Fn800BBD4CGroupData;

struct Fn800BBD4CTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a;
    u8 timer_1b;
    u8 pad_1c[0x24 - 0x1c];
    Fn800BBD4COwner *owner_24;
};

struct Fn800BBD4CSub {
    u8 pad_000[0x1a0];
    u32 field_1a0;
    u8 pad_1a4[0x260 - 0x1a4];
    void (*callback_260)(void);
    u8 pad_264[0x31c - 0x264];
    void (*callback_31c)(void);
};

struct Fn800BBD4CGroupData {
    u32 field_00;
    u8 pad_04[0x44];
    u32 field_48;
};

struct Fn800BBD4CGroup {
    u8 pad_00[0x10];
    Fn800BBD4CGroupData *data_10;
};

struct Fn800BBD4COwner {
    u8 pad_000[0x18];
    u32 flags_018;
    u8 pad_01c[0x100 - 0x1c];
    void *data_100;
    u8 pad_104[0x1c8 - 0x104];
    Fn800BBD4CGroup *group_1c8;
    u8 pad_1cc[0x1d8 - 0x1cc];
    Fn800BBD4CSub *sub_1d8;
    u8 pad_1dc[0x1fa - 0x1dc];
    u8 byte_1fa;
    u8 byte_1fb;
    u8 pad_1fc[0x268 - 0x1fc];
    void *data_268;
    u8 byte_26c;
};

extern const f32 lbl_80348F80;
extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);
extern void actor_script_state_create(Fn800BBD4CTask *task);
extern void *object_texture_list(Fn800BBD4COwner *owner);
extern void texture_cache_register_list(void *resource);
extern u32 route_chain_list_word(Fn800BBD4COwner *owner, s32 index);
extern s32 actor_route_animation(s32 index, Fn800BBD4COwner *owner, f32 value);
extern void route_object_refresh_chain_word(s32 index, Fn800BBD4COwner *owner);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void putmodel_ex_fill_pose(Fn800BBD4COwner *owner, void *data);

void putmodel_ex_setup(Fn800BBD4CTask *task, Fn800BBD4COwner *owner) {
    Fn800BBD4CSub *sub;
    Fn800BBD4CGroupData *group_data;
    void *data;

    group_data = owner->group_1c8->data_10;
    task->timer_1b = 0xfa;
    owner->byte_26c = 1;
    if (owner->group_1c8->data_10->field_00 < 60) {
        task->state_19 = 4;
    } else {
        actor_script_state_create(task);

        sub = owner->sub_1d8;
        if (sub != 0) {
            sub->field_1a0 = 0;
            sub->callback_260 = effect_callback0_empty;
            sub->callback_31c = particle_emitter_callback13;
        }

        owner->data_268 = arena_allocate_counted_list0(1, 0x124);
        owner->data_100 = object_texture_list(owner);
        if (owner->data_100 != 0) {
            texture_cache_register_list(owner->data_100);
        }

        if (route_chain_list_word(owner, 0) != 0) {
            actor_route_animation(0, owner, lbl_80348F80);
        }
        if (route_chain_list_word(owner, 1) != 0) {
            route_object_refresh_chain_word(1, owner);
        }

        owner->flags_018 |= 0x1800;
        data = owner->data_268;
        putmodel_ex_fill_pose(owner, data);

        if (group_data->field_48 != 0) {
            task->owner_24->byte_1fa = 1;
            task->state_19 = 2;
        } else {
            task->owner_24->byte_1fb = 1;
            task->state_19 = 1;
        }
    }
}
