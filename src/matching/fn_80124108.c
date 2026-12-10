typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Vec3 {
    float x, y, z;
} Vec3;
typedef struct Context {
    u8 pad00[0xE8];
    void *animation;
    u8 padEC[0x14];
    void *resource;
    u8 pad104[0xE0];
    u8 *aux;
    u8 pad1E8[0x54];
    u8 *work;
    u8 pad240[0x30];
} Context;
typedef struct Task {
    u8 pad00[0x19];
    u8 phase;
    u8 pad1A[10];
    Context *context;
} Task;
extern const float lbl_8034A170, lbl_8034A174, lbl_8034A178;
extern void texture_cache_register_list(void *), actor_script_state_create(Task *), actor_script_state_free(Context *), route_task_release(Task *);
extern void *arena_allocate_counted_flagged_list0(u32, u32), *memset(void *, int, unsigned long);
extern void ship_route_owner_register(int, Context *, void *, void (*)(void)), ship_owner_bind_matrices(int, void *, void *);
extern void script_handler_install(Context *, int, void (*)(void));
extern void ship_escort_reinit_route(void), ship_route_callback_copy_transform(void);
extern int script_actor_step(Context *);
extern void render_matrix_set_identity(void *), ship_owner_apply_transform_and_action(void *, Task *), ship_actor_draw_static(Context *, void *),
    ship_actor_draw_animated(Context *, void *);
extern void ship_record_build_transform(void *, void *), ship_record_update_from_input(void *), ship_lane_table_sample(void *, int, float);
extern float vector_length(Vec3 *);
extern void ship_context_apply_position_rotation(void *, Context *), ship_actor_sample_animation_into(Context *, Context *), arena_free_list0_clone(void *),
    texture_cache_release_list(void *, int);
void ship_actor_task_work_block(Task *task)
{
    Context *state = task->context;
    u8 *work;
    Context transform;
    Vec3 difference;
    switch (task->phase) {
    case 0:
    case 254:
        texture_cache_register_list(state->resource);
        state->aux = arena_allocate_counted_flagged_list0(1, 0x88);
        work = arena_allocate_counted_flagged_list0(1, 0xAF0);
        memset(work, 0, 0xAF0);
        state->work = work;
        ship_route_owner_register(1, state, work + 0xF0, ship_escort_reinit_route);
        ship_owner_bind_matrices(1, work + 0x70, work + 0xB0);
        actor_script_state_create(task);
        script_handler_install(state, 1, ship_route_callback_copy_transform);
        task->phase = 1;
        break;
    case 1:
        work = state->work;
        if (script_actor_step(task->context) == 1) {
            render_matrix_set_identity(work + 0xB0);
            ship_owner_apply_transform_and_action(work + 0xB0, task);
            break;
        }
        if (!*(u32 *)(state->aux + 0x84))
            break;
        if (state->animation)
            ship_actor_draw_animated(state, work + 0x70);
        else
            ship_actor_draw_static(state, work + 0x70);
        ship_record_build_transform(work + 0xF0, work + 0xB0);
        ship_record_update_from_input(work + 0xF0);
        ship_lane_table_sample((u8 *)state + 0x38, 1, lbl_8034A170);
        ship_lane_table_sample(work, 1, lbl_8034A174);
        ship_lane_table_sample(work + 0x24, 1, lbl_8034A170);
        ship_lane_table_sample(work + 0x48, 1, lbl_8034A178);
        difference.x = *(float *)(work + 0x24) - *(float *)(work + 0x48);
        difference.y = *(float *)(work + 0x28) - *(float *)(work + 0x4C);
        difference.z = *(float *)(work + 0x2C) - *(float *)(work + 0x50);
        *(float *)(work + 0x6C) = vector_length(&difference);
        render_matrix_set_identity(work + 0xB0);
        ship_context_apply_position_rotation(work + 0xB0, state);
        if (state->animation) {
            ship_actor_sample_animation_into(state, &transform);
            ship_context_apply_position_rotation(work + 0xB0, &transform);
        }
        render_matrix_set_identity(work + 0x70);
        ship_context_apply_position_rotation(work + 0x70, state);
        ship_owner_bind_matrices(1, work + 0x70, work + 0xB0);
        break;
    case 255:
        arena_free_list0_clone(state->work);
        state->work = 0;
        arena_free_list0_clone(state->aux);
        actor_script_state_free(task->context);
        if (state->resource)
            texture_cache_release_list(state->resource, 0);
        route_task_release(task);
        break;
    }
}
