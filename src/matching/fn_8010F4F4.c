typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ScriptedCollisionObjectTaskChild ScriptedCollisionObjectTaskChild;
typedef struct ScriptedCollisionObjectTaskOwner ScriptedCollisionObjectTaskOwner;
typedef struct ScriptedCollisionObjectTaskGlobal ScriptedCollisionObjectTaskGlobal;
typedef struct ScriptedCollisionObjectTaskResource ScriptedCollisionObjectTaskResource;

struct ScriptedCollisionObjectTaskChild {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03C;
    u8 pad_040[0xC0];
    void *resource_100;
    u8 pad_104[0xB8];
    void *resource_1BC;
};

struct ScriptedCollisionObjectTaskOwner {
    u8 pad_000[0x19];
    u8 state_019;
    u8 pad_01A[0xA];
    ScriptedCollisionObjectTaskChild *child_024;
};

struct ScriptedCollisionObjectTaskGlobal {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03C;
};

struct ScriptedCollisionObjectTaskResource {
    u8 pad_000[0x04];
    s32 field_004;
    u8 pad_008[0x0C];
    s16 flags_014;
};

extern ScriptedCollisionObjectTaskGlobal *player_actor;
extern const f32 lbl_80349D44;
extern const f32 lbl_80349DA4;

extern void collision_list_update_world(void *resource);
extern void actor_script_state_create(ScriptedCollisionObjectTaskOwner *owner);
extern s32 script_actor_step(ScriptedCollisionObjectTaskChild *child);
extern f32 geometry_points_distance(const void *first, const void *second);
extern void actor_script_state_free(ScriptedCollisionObjectTaskChild *child);
extern void field_object_release_model(ScriptedCollisionObjectTaskOwner *owner);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(ScriptedCollisionObjectTaskOwner *owner);

void scripted_collision_object_task(ScriptedCollisionObjectTaskOwner *owner)
{
    ScriptedCollisionObjectTaskChild *child = owner->child_024;

    switch (owner->state_019) {
    case 0:
    case 0xFE:
        collision_list_update_world(child->resource_1BC);
        actor_script_state_create(owner);
        owner->state_019 = 1;
        break;
    case 1:
        if (script_actor_step(child) == 0 && child->resource_1BC != 0) {
            f32 child_value = child->field_03C;
            f32 global_value = player_actor->field_03C;

            player_actor->field_03C = lbl_80349D44;
            child->field_03C = lbl_80349D44;
            ((ScriptedCollisionObjectTaskResource *)child->resource_1BC)->field_004 = 0;
            if (lbl_80349DA4 > geometry_points_distance(&child->field_038,
                                           &player_actor->field_038)) {
                ((ScriptedCollisionObjectTaskResource *)child->resource_1BC)->flags_014 &= ~0x8000;
            }
            child->field_03C = child_value;
            player_actor->field_03C = global_value;
            collision_list_update_world(child->resource_1BC);
        }
        break;
    case 0xFF:
        actor_script_state_free(child);
        field_object_release_model(owner);
        if (child->resource_100 != 0) {
            texture_cache_release_list(child->resource_100, 0);
        }
        route_task_release(owner);
        break;
    }
}
