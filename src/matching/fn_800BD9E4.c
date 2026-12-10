typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Snapshot {
    u32 words[0x49];
} Snapshot;
typedef struct Task Task;
typedef struct Actor Actor;
typedef struct Controller {
    u8 pad[0x1A0];
    u32 state;
    u8 pad1A4[0xBC];
    void (*update)(void);
    u8 pad264[0xB8];
    void (*finish)(void);
} Controller;
typedef struct Context {
    u8 pad[0x10];
    u8 *settings;
} Context;
typedef struct SlotList {
    Task **slots;
    u32 count;
} SlotList;
struct Task {
    u8 pad00[0xC];
    void *owner;
    u8 pad10[8];
    u8 flags, state, unused, priority;
    u8 pad1C[8];
    Actor *actor;
};
struct Actor {
    u8 pad0[0xE4];
    u8 *model;
    u8 padE8[0x18];
    u8 **render_model;
    u8 pad104[0x72];
    u16 variant;
    u16 type;
    u16 id;
    u8 pad17C[0x4C];
    Context *context;
    u8 pad1CC[0xC];
    Controller *controller;
    u8 pad1DC[0x1E];
    s8 start_child;
    s8 restart;
    u16 status;
    u8 pad1FE[0x1E];
    u8 flag21C;
    u8 pad21D[0x15];
    u16 counter;
    u8 pad234[0x2];
    u16 capacity;
    u16 slot;
    u8 pad23A[0x22];
    void *model_handle;
    void *child_or_snapshot;
    SlotList *children;
    Snapshot *snapshot;
    u8 active;
};
extern int snapshot_special_actor_id;
extern u8 main_mode_states[], party_route[];
extern void *model_uv_table_build(void *);
extern void actor_script_state_create(Task *);
extern void effect_callback0_empty(void), particle_emitter_callback13(void), snapshot_child_task(void);
extern void effect_attach_apply_if_fixed(Actor *);
extern SlotList *slot_list_allocate(int);
extern void *arena_allocate_counted_list0(int, u32);
extern u8 **object_texture_list(Actor *);
extern void texture_cache_register_list(void *);
extern void snapshot_effect_state_from_settings(Actor *, Snapshot *);
extern void effect_motion_start(Actor *, int, float);
extern void effect_chunk_select(Actor *, int);
extern void texcoord_table_free(void *);
extern int script_actor_step(Actor *), actor_poll_sync_record(Actor *);
extern void effect_attach_update(Actor *, void *), effect_object_resolve_placement(Actor *);
extern Task *slot_list_find_finished(SlotList *, int);
extern void slot_list_release_children(SlotList *, int);
extern Task *effect_child_spawn(Task *, void (*)(void), u16, Context *);
extern int slot_list_insert(SlotList *, Task *, int);
extern void snapshot_child_prime(Task *, Snapshot *);
extern void actor_script_state_free(Actor *);
extern void slot_list_free(SlotList *, int);
extern void texture_cache_release_list(void *, int);
extern void arena_free_list0(void *);
extern void route_task_release(Task *), effect_particles_run(void *);
static inline void ClearSnapshot(Snapshot **slot)
{
    if (*slot) {
        arena_free_list0(*slot);
        *slot = 0;
    }
}
static inline int SpecialStage(void)
{
    int result = 0;
    if (*(int *)(party_route + 4) >= 500 && *(int *)(party_route + 4) < 600)
        result = 1;
    return result ? 1 : 0;
}
void snapshot_effect_task(Task *task)
{
    u8 *settings;
    Actor *actor = task->actor;
    Task *child;
    Snapshot *destination;
    Controller *controller;

    settings = actor->context->settings;
    if (actor->id == 0x4E17)
        snapshot_special_actor_id = 0x4E17;
    else if (actor->id == 0x7562)
        snapshot_special_actor_id = 0x7562;
    else
        snapshot_special_actor_id = 0;
    if (task->flags & 0x20)
        task->state = 0xFF;
    if (*(int *)(main_mode_states + 0x18) == 15)
        task->state = 0xFF;
    switch (task->state) {
    case 0:
        task->priority = 250;
        actor->active = 1;
        if (*(u32 *)actor->context->settings < 60) {
            task->state = 4;
            break;
        }
        actor->status = 0;
        actor->start_child = 0;
        actor->restart = 0;
        actor->counter = 0;
        actor->flag21C = 0;
        if (actor->model && !actor->model_handle)
            actor->model_handle = model_uv_table_build(actor->model + 8);
        actor_script_state_create(task);
        controller = actor->controller;
        if (controller) {
            controller->state = 0;
            controller->update = effect_callback0_empty;
            controller->finish = particle_emitter_callback13;
        }
        effect_attach_apply_if_fixed(actor);
        actor->capacity = 1;
        actor->children = slot_list_allocate(actor->capacity);
        actor->snapshot = arena_allocate_counted_list0(1, 0x124);
        actor->render_model = object_texture_list(actor);
        if (actor->render_model)
            texture_cache_register_list(actor->render_model);
        snapshot_effect_state_from_settings(actor, actor->snapshot);
        if (*(u32 *)(settings + 0x48) != 0) {
            task->actor->start_child = 1;
            task->state = 2;
        } else {
            task->actor->restart = 1;
            task->state = 1;
        }
        /* Initialization deliberately performs the active-state update too. */
    case 1:
        if (actor->restart) {
            effect_motion_start(actor, 0, *(float *)(settings + 0x74));
            effect_chunk_select(actor, 1);
            if (actor->model_handle) {
                texcoord_table_free(actor->model_handle);
                actor->model_handle = 0;
            }
            actor->child_or_snapshot = 0;
            actor->restart = 0;
        }
        if (!SpecialStage() && script_actor_step(actor) != 0 && *(u32 *)(settings + 0x48) != 0 &&
            actor_poll_sync_record(actor) == 1) {
            task->actor->start_child = 1;
            task->state = 2;
        }
        break;
    case 2:
        controller = actor->controller;
        child = actor->child_or_snapshot;
        if (actor->start_child)
            effect_attach_update(actor, controller);
        script_actor_step(actor);
        effect_object_resolve_placement(actor);
        if (actor->start_child) {
            actor->status = 0;
            actor->start_child = 0;
            actor->restart = 0;
            actor->counter = 0;
            actor->flag21C = 0;
            if (actor->model && !actor->model_handle)
                actor->model_handle = model_uv_table_build(actor->model + 8);
            child = slot_list_find_finished(actor->children, actor->capacity);
            if (child == 0) {
                if (actor->children->count >= actor->capacity)
                    slot_list_release_children(actor->children, actor->capacity);
                child = effect_child_spawn(task, snapshot_child_task, actor->type, actor->context);
                child->actor->child_or_snapshot = arena_allocate_counted_list0(1, 0x124);
                child->actor->slot = slot_list_insert(actor->children, child, actor->capacity);
                child->actor->variant = *(u32 *)(child->actor->context->settings + 0x18);
                if (child->actor->id == 13000)
                    snapshot_special_actor_id = 13000;
                else if (child->actor->id == 13005)
                    snapshot_special_actor_id = 13005;
                else
                    snapshot_special_actor_id = 0;
            } else
                child->state = 6;
            destination = child->actor->child_or_snapshot;
            *destination = *actor->snapshot;
            snapshot_child_prime(task, destination);
            actor->start_child = 0;
            actor->child_or_snapshot = child;
        }
        if (child->state == 3) {
            task->actor->restart = 1;
            task->state = 1;
        }
        break;
    case 3:
    case 0xFF:
        actor_script_state_free(actor);
        slot_list_free(actor->children, actor->capacity);
        if (actor->model_handle)
            texcoord_table_free(actor->model_handle);
        if (actor->render_model && *(u32 *)(*actor->render_model + 8) != 0)
            texture_cache_release_list(actor->render_model, 0);
        if (actor->snapshot)
            ClearSnapshot(&actor->snapshot);
        actor->snapshot = 0;
        actor->children = 0;
        actor->child_or_snapshot = 0;
        actor->model_handle = 0;
        route_task_release(task);
        break;
    case 4:
        if (*(u32 *)actor->context->settings >= 60)
            task->state = 0;
        break;
    case 5: /* no update in this state */
    default:
        break;
    }
    effect_particles_run(task->owner);
}
