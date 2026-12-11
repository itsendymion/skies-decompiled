typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ScriptedRouteCollisionTaskChild ScriptedRouteCollisionTaskChild;
typedef struct ScriptedRouteCollisionTaskObject ScriptedRouteCollisionTaskObject;
typedef struct ScriptedRouteCollisionTaskResource ScriptedRouteCollisionTaskResource;

struct ScriptedRouteCollisionTaskResource {
    u8 pad_00[0x20];
    void *target_20;
};

struct ScriptedRouteCollisionTaskChild {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    u8 pad_044[4];
    s32 field_048;
    s32 field_04C;
    u8 pad_050[0xB0];
    void *resource_100;
    f32 field_104;
    f32 field_108;
    f32 field_10C;
    u8 pad_110[0xA8];
    void *handle_1B8;
    ScriptedRouteCollisionTaskResource *resource_1BC;
    u8 pad_1C0[0x4C];
    s32 field_20C;
    s32 field_210;
    s32 field_214;
};

struct ScriptedRouteCollisionTaskObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    ScriptedRouteCollisionTaskChild *child_24;
};

extern void actor_script_state_create(ScriptedRouteCollisionTaskObject *object);
extern s32 script_actor_step(ScriptedRouteCollisionTaskChild *child);
extern void collision_list_update_world(ScriptedRouteCollisionTaskResource *resource);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void texture_cache_register_list(void *resource);
extern void *ground_probe_state_new(u32 first, u32 second, s32 count);
extern void route_object_draw_plain_wrapped(ScriptedRouteCollisionTaskChild *child);
extern void arena_free_list0_clone(void *handle);
extern void field_object_release_model(ScriptedRouteCollisionTaskObject *object);

void scripted_route_collision_task(ScriptedRouteCollisionTaskObject *object)
{
    ScriptedRouteCollisionTaskChild *child = object->child_24;

    switch (object->state_19) {
    case 0:
    case 0xFE:
        if (child->resource_100 != 0) {
            texture_cache_register_list(child->resource_100);
        }
        child->handle_1B8 = ground_probe_state_new(0xFFFF, 0xFFFF, 1);
        child->field_104 = child->field_038;
        child->field_108 = child->field_03C;
        child->field_10C = child->field_040;
        child->field_20C = 0;
        child->field_210 = child->field_048;
        child->field_214 = child->field_04C;
        child->resource_1BC->target_20 = &child->field_20C;
        actor_script_state_create(object);
        object->state_19 = 1;
        break;
    case 1:
        if (script_actor_step(object->child_24) == 0) {
            collision_list_update_world(child->resource_1BC);
            child->field_20C = 0;
            child->field_210 = child->field_048;
            child->field_214 = child->field_04C;
            route_object_draw_plain_wrapped(child);
        }
        break;
    case 0xFF:
        if (script_actor_step(object->child_24) == 0) {
            if (child->resource_100 != 0) {
                texture_cache_release_list(child->resource_100, 0);
            }
            arena_free_list0_clone(child->handle_1B8);
            field_object_release_model(object);
        }
        break;
    }
}
