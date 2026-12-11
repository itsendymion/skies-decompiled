typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SphereRidingObjectTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} SphereRidingObjectTaskVec3;

typedef struct SphereRidingObjectTaskRoute {
    u8 pad_000[8];
    u32 field_008;
    f32 field_00C;
    f32 field_010;
    u8 pad_014[0x18];
    u32 field_02C;
    u8 pad_030[8];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    u8 pad_044[0xC];
    f32 field_050;
    f32 field_054;
    f32 field_058;
    u8 pad_05C[0xA4];
    void *resource_100;
    u8 pad_104[0x6A];
    u16 field_16E;
    u8 pad_170[6];
    u16 field_176;
} SphereRidingObjectTaskRoute;

typedef struct SphereRidingObjectTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    SphereRidingObjectTaskRoute *route_24;
} SphereRidingObjectTaskTask;

typedef struct SphereRidingObjectTaskGlobal {
    u8 pad_00[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
} SphereRidingObjectTaskGlobal;

extern const f32 lbl_80349154;
extern const f32 lbl_8034915C;
extern const f32 lbl_80349188;
extern const f32 lbl_8034918C;
extern const f32 lbl_80349190;
extern const f32 lbl_80349194;
extern const f32 lbl_80349198;
extern const f32 lbl_8034919C;
extern const f32 lbl_803491A0;
extern SphereRidingObjectTaskGlobal *player_actor;

extern void clip_planes_pop(void);
extern void clip_planes_push(SphereRidingObjectTaskTask *task);
extern void clip_planes_set(f32 x, f32 y);
extern void scene_light_restore_set(void);
extern void scene_light_save_set(void);
extern void scene_light_set_first_ambient(f32 x, f32 y, f32 z);
extern void route_object_draw_plain_wrapped(SphereRidingObjectTaskRoute *route);
extern void route_task_release(SphereRidingObjectTaskTask *task);
extern void texture_cache_release_list(void *resource, u32 mode);
extern void texture_cache_register_list(void *resource);
extern f32 math_signed_sqrt(double value);
extern f32 vector_squared_length(const SphereRidingObjectTaskVec3 *vector);

void sphere_riding_object_task(SphereRidingObjectTaskTask *task)
{
    SphereRidingObjectTaskRoute *route;
    SphereRidingObjectTaskVec3 delta;
    f32 distance;

    clip_planes_push(task);
    clip_planes_set(lbl_80349188, lbl_8034918C);

    route = task->route_24;
    switch (task->state_19) {
    case 0:
        if (route->resource_100 != 0) {
            texture_cache_register_list(route->resource_100);
        }
        route->field_176 = 4;
        route->field_176 = 0;
        route->field_176 = 0;
        route->field_02C = 0;
        route->field_00C = lbl_80349190;
        route->field_010 = lbl_80349194;
        route->field_008 = 1;
        route->field_16E = 1;
        route->field_050 = lbl_80349198;
        route->field_054 = lbl_80349198;
        route->field_058 = lbl_80349198;
        task->state_19 = 10;
        break;

    case 10:
        if (player_actor == 0) {
            return;
        }

        delta.x = player_actor->field_038 - route->field_038;
        delta.y = lbl_80349154;
        delta.z = player_actor->field_040 - route->field_040;
        distance = vector_squared_length(&delta);
        if (distance <= lbl_8034919C) {
            route->field_03C = math_signed_sqrt(lbl_803491A0 - distance);
        }
        scene_light_save_set();
        scene_light_set_first_ambient(lbl_8034915C, lbl_8034915C, lbl_8034915C);
        route_object_draw_plain_wrapped(route);
        scene_light_restore_set();
        break;

    case 0xFE:
        break;

    case 0xFF:
        if (route->resource_100 != 0) {
            texture_cache_release_list(route->resource_100, 0);
        }
        route_task_release(task);
        break;
    }

    clip_planes_pop();
}
