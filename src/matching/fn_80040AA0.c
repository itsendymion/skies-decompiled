typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct Config {
    u8 pad00[8]; u32 model; u8 pad0C[4]; u32 flags;
    s16 activation, start, duration, initial_flag, fade_duration, selector;
    Vec3 position; float speed; u8 pad30[0x14]; s16 interval;
} Config;
typedef struct Task Task;
typedef struct State {
    s16 current, tick; void *handle; Task *owner; float intensity;
    s16 angle; u8 pad12[2]; float value14; Vec3 position, velocity;
    s16 remaining; u8 pad32[2]; Config *config;
} State;
typedef struct Snapshot { u8 bytes[0x4C]; } Snapshot;
typedef struct Payload { Snapshot snapshot; State *state; u32 model; int marker; } Payload;
struct Task { u8 pad00[0x18]; u8 flags, phase; u8 pad1A[0xA]; Payload *payload; };
typedef struct Globals { u8 pad00[0x1C4]; int count; } Globals;
extern Globals battle_state;
extern void battle_mld_add_reference(u32), battle_mld_file_id_release(u32), battle_homing_projectile_sprite_task(Task *);
extern void battle_effect_attachment_matrix_create(u32, Task *, u32, void **);
extern void battle_point_transform_optional(Vec3 *, Vec3 *, void *), battle_object_copy_registry_position(Task *, Vec3 *);
extern void battle_vector_subtract(Vec3 *, Vec3 *, Vec3 *), battle_vector_normalise(Vec3 *), battle_vector_copy(Vec3 *, Vec3 *);
extern Task *battle_task_node_create_counted(void (*)(Task *));
extern void arena_allocate_filled(void *, int, int), arena_free_list0_clone(void *), battle_command_task_abort_check(void *, u8 *);
extern void battle_motion_matrix_remove_by_node(void *, void *, u16);
static inline void release_transform(u32 flags, Task *owner, s16 selector, void **handle)
{
    void *transform = *handle;
    if (transform != 0) {
        switch (flags & 15) {
        case 0: case 4: case 5: break;
        default:
            battle_motion_matrix_remove_by_node(transform, *(void **)((u8 *)owner->payload->state + 0x154), (u16)selector);
            break;
        }
        arena_free_list0_clone(*handle);
    }
}
void battle_homing_projectile_emitter_task(Task *task)
{
    Payload *payload = task->payload;
    State *state = payload->state;
    switch (task->phase) {
    case 0:
        battle_mld_add_reference(state->config->model);
        task->phase = 1;
        task->payload->model = state->config->model;
        task->payload->marker = -1;
    case 1:
        if (state->current < state->config->activation) break;
        task->phase = 3;
        battle_effect_attachment_matrix_create(state->config->flags, state->owner, state->config->selector, &state->handle);
        state->remaining = state->config->duration;
        break;
    case 3:
        if (state->current >= state->config->start + state->config->duration) {
            task->phase = 250;
        } else if (state->tick % state->config->interval == 0) {
            Vec3 origin, target, direction;
            Task *child;
            Payload *child_payload;
            State *child_state;
            battle_point_transform_optional(&state->config->position, &origin, state->handle);
            battle_object_copy_registry_position(state->owner, &target);
            battle_vector_subtract(&origin, &target, &direction);
            battle_vector_normalise(&direction);
            child = battle_task_node_create_counted(battle_homing_projectile_sprite_task);
            arena_allocate_filled(&child->payload, 0x58, 0);
            child_payload = child->payload;
            child_payload->snapshot = payload->snapshot;
            arena_allocate_filled(&child_payload->state, 0x38, 0);
            child_state = child_payload->state;
            child_state->owner = state->owner;
            child_state->config = state->config;
            battle_vector_copy(&origin, &child_state->position);
            child_state->velocity.x = direction.x * state->config->speed;
            child_state->velocity.y = direction.y * state->config->speed;
            child_state->velocity.z = direction.z * state->config->speed;
            child_state->remaining = state->remaining;
            if (state->current >= state->config->start) {
                state->remaining -= state->config->interval;
                if (state->remaining < 0) task->phase = 250;
            }
        }
        state->tick++;
        break;
    case 249:
    case 250:
        battle_mld_file_id_release(state->config->model);
        release_transform(state->config->flags, state->owner, state->config->selector, &state->handle);
        arena_free_list0_clone(state);
        task->flags |= 0x40;
        battle_state.count--;
        return;
    }
    state->current++;
    battle_command_task_abort_check(state->config, &task->phase);
}
