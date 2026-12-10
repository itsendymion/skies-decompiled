typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn8010E074Child Fn8010E074Child;
typedef struct Fn8010E074Object Fn8010E074Object;

struct Fn8010E074Child {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    u8 pad_044[0xBC];
    void *resource_100;
    u8 pad_104[0xB8];
    void *resource_1BC;
};

struct Fn8010E074Object {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    Fn8010E074Child *child_24;
};

extern const f32 lbl_80349D48;
extern u32 player_change_saved_model;
extern u32 player_change_request;

extern void actor_script_state_create(Fn8010E074Object *object);
extern void script_actor_step(Fn8010E074Child *child);
extern void actor_script_state_free(Fn8010E074Child *child);
extern void route_task_release(Fn8010E074Object *object);
extern void player_change_execute(s32 value);
extern void collision_list_update_world(void *resource);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void texture_cache_register_list(void *resource);

void scripted_stand_in_task(Fn8010E074Object *object)
{
    Fn8010E074Child *child = object->child_24;

    switch (object->state_19) {
    case 0:
    case 0xFE:
        if (child->resource_100 != 0) {
            texture_cache_register_list(child->resource_100);
        }
        object->state_19 = 1;
        child->field_038 = lbl_80349D48;
        child->field_03C = lbl_80349D48;
        child->field_040 = lbl_80349D48;
        collision_list_update_world(child->resource_1BC);
        actor_script_state_create(object);
        break;
    case 1:
        script_actor_step(child);
        break;
    case 0xFF:
        if (player_change_saved_model != 0) {
            player_change_request = 0x7FFFFFFF;
            player_change_execute(0x7FFFFFFF);
        }
        actor_script_state_free(object->child_24);
        if (child->resource_100 != 0) {
            texture_cache_release_list(child->resource_100, 0);
        }
        route_task_release(object);
        break;
    }
}
