typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef struct Vec3 {
    f32 x, y, z;
} Vec3;
typedef struct Object {
    u8 pad00[4];
    u8 kind04;
    u8 pad05[0x2F];
    u16 field34;
} Object;
typedef struct Transform {
    u8 matrix00[0x40];
    u8 matrix40[0x40];
    u8 matrix80[0x40];
    u8 padC0[0x9B0];
    s32 countdownA70;
} Transform;
typedef struct Slot {
    Object *object;
    Transform *transform;
} Slot;
typedef struct Route {
    u8 pad00[0x38];
    Vec3 position38;
    u8 pad44[0xBC];
    void *model100;
    u8 pad104[0xE0];
    void *allocation1E4;
    u8 pad1E8[0x54];
    Slot *slot23C;
} Route;
typedef struct Task {
    u8 pad00[0x19];
    u8 state19;
    u8 pad1A[0xA];
    Route *route24;
} Task;
extern const f32 lbl_8034A350;
extern u32 lbl_80346EC8;
extern void texture_cache_register_list(void *);
extern void *arena_allocate_counted_flagged_list0(s32, s32);
extern void actor_script_state_create(Task *);
extern void script_handler_install(Route *, s32, void (*)(void));
extern void ship_route_slot_route_callback(void);
extern void ship_selector_route_callback(void);
extern Slot *ship_selector_create_work_slot(Route *);
extern void ship_route_owner_register(s32, Route *, void *, void (*)(void));
extern void ship_owner_bind_matrices(s32, void *, void *);
extern s32 script_actor_step(Route *);
extern void render_matrix_set_identity(void *);
extern void ship_selector_event_probe_and_toggle(Route *, Object *);
extern void ship_context_apply_position_rotation(void *, Route *);
extern void ship_selector_event_apply_mode(Route *, Object *);
extern void ship_selector_draw_actor(Route *, Slot *);
extern void ship_path_sample_forward(Vec3 *, s32, f32);
extern void ship_selector_dispatch_updates(Route *, void *, Object *);
extern void ship_selector_update(Route *, Slot *);
extern void ship_spec_value_match_flag(Route *, Object *, Task *);
extern void matrix_transform_copy_to_object(Route *, void *, u8);
extern void ship_selector_resources_free(Slot *);
extern void arena_free_list0_clone(void *);
extern void actor_script_state_free(Route *);
extern void texture_cache_release_list(void *, s32);
extern void route_task_release(Task *);
void ship_route_slot_task(Task *task)
{
    Route *route;
    Slot *slot;
    Transform *transform;
    void *destination;
    Object *object;
    route = task->route24;
    switch (task->state19) {
    case 0:
    case 0xFE:
        texture_cache_register_list(route->model100);
        route->allocation1E4 = arena_allocate_counted_flagged_list0(1, 0x88);
        actor_script_state_create(task);
        script_handler_install(route, 1, ship_route_slot_route_callback);
        slot = ship_selector_create_work_slot(route);
        route->slot23C = slot;
        transform = slot->transform;
        ship_route_owner_register(1, route, transform->matrix80, ship_selector_route_callback);
        ship_owner_bind_matrices(1, transform, transform->matrix40);
        task->state19 = 1;
        break;
    case 1:
        slot = route->slot23C;
        transform = slot->transform;
        object = slot->object;
        if (script_actor_step(task->route24) != 0) {
            render_matrix_set_identity(transform->matrix40);
            ship_selector_event_probe_and_toggle(route, object);
            ship_context_apply_position_rotation(transform->matrix40, route);
            break;
        }
        destination = transform->matrix80;
        ship_selector_event_apply_mode(route, object);
        ship_selector_draw_actor(route, slot);
        ship_path_sample_forward(&route->position38, 1, lbl_8034A350);
        ship_selector_dispatch_updates(route, destination, object);
        ship_selector_update(route, slot);
        ship_spec_value_match_flag(route, object, task);
        matrix_transform_copy_to_object(route, destination, object->kind04);
        object->field34 = 0;
        if (transform->countdownA70 != 0)
            transform->countdownA70--;
        break;
    case 0xFF:
        ship_selector_resources_free(route->slot23C);
        route->slot23C = 0;
        arena_free_list0_clone(route->allocation1E4);
        route->allocation1E4 = 0;
        lbl_80346EC8 = 0;
        actor_script_state_free(task->route24);
        if (route->model100 != 0)
            texture_cache_release_list(route->model100, 0);
        route_task_release(task);
        break;
    }
}
