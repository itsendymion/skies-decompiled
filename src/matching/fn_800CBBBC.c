typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SpawnedParticleGridTaskSpec {
    f32 base_00;
    f32 range_04;
    f32 value_08;
    f32 value_0C;
    f32 value_10;
    void *resource_14;
    s16 count_18;
    s16 value_1A;
    s16 value_1C;
    s16 value_1E;
} SpawnedParticleGridTaskSpec;

typedef struct SpawnedParticleGridTaskEntry {
    u32 value_00;
} SpawnedParticleGridTaskEntry;

typedef struct SpawnedParticleGridTaskList {
    u32 count_00;
    SpawnedParticleGridTaskEntry *entries_04[1];
} SpawnedParticleGridTaskList;

typedef struct SpawnedParticleGridTaskNode {
    u8 pad_00[0x14];
    SpawnedParticleGridTaskList *list_14;
} SpawnedParticleGridTaskNode;

typedef struct Motion { f32 velocity[3]; s32 countdown_0C; } Motion;

typedef struct SpawnedParticleGridTaskActor {
    u8 pad_000[0x1C];
    f32 timer_01C;
    u8 pad_020[0x18];
    f32 position_038[3];
    u8 pad_044[0x1C];
    f32 value_060;
    u8 pad_064[0x80];
    u32 value_0E4;
    u8 pad_0E8[0x1C];
    f32 anchor_104[3];
    s32 value_110;
    u8 pad_114[0x44];
    f32 value_158;
    f32 value_15C;
    f32 value_160;
    u8 pad_164[0x1C];
    s32 count_180;
    u8 pad_184[0x34];
    void *handle_1B8;
    u8 pad_1BC[0x0C];
    SpawnedParticleGridTaskNode *node_1C8;
    u8 pad_1CC[0x30];
    s16 count_1FC;
    u8 pad_1FE[2];
    s16 value_200;
    s16 value_202;
    s16 value_204;
    u8 pad_206[0x36];
    void *resource_23C;
    u8 pad_240[0xC];
    f32 value_24C;
    f32 value_250;
    f32 value_254;
    u8 pad_258[4];
    Motion *motion_25C;
    u8 pad_260[8];
    SpawnedParticleGridTaskSpec *spec_268;
} SpawnedParticleGridTaskActor;

typedef struct SpawnedParticleGridTaskOwner {
    u8 pad_000[0x202];
    s16 count_202;
    u8 pad_204[0x28];
    u16 flags_22C;
} SpawnedParticleGridTaskOwner;

typedef struct SpawnedParticleGridTaskParent {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x0B];
    SpawnedParticleGridTaskOwner *owner_24;
} SpawnedParticleGridTaskParent;

typedef struct SpawnedParticleGridTaskTask {
    u8 pad_00[0x08];
    SpawnedParticleGridTaskParent *parent_08;
    u8 pad_0C[0x0D];
    u8 state_19;
    u8 pad_1A[0x0A];
    SpawnedParticleGridTaskActor *actor_24;
} SpawnedParticleGridTaskTask;

extern f32 lbl_80349270;
extern const f32 lbl_80349260;

extern s32 game_rand(void);
extern void *ground_probe_state_new(s32 arg0, s32 arg1, s32 arg2);
extern void particle_grid_move_and_release(SpawnedParticleGridTaskActor *actor);
extern void particle_grid_move_draw(SpawnedParticleGridTaskActor *actor);
extern void particle_grid_allocate_sphere(SpawnedParticleGridTaskActor *actor);
extern s32 fade_layer_object_shown(SpawnedParticleGridTaskActor *actor);
extern void route_object_draw_plain_wrapped(SpawnedParticleGridTaskActor *actor);
extern void arena_free_list0_clone(void *resource);
extern void route_task_release(SpawnedParticleGridTaskTask *task);

/* Matching-only ordering for the shared pool at 80349278; the configured
 * relinker discards these helpers and duplicate literals. */
static double order_signed_bias(void) { return 4503601774854144.0; }
static f32 order_index_bias(void) { return 0.2f; }
static f32 order_fade_step(void) { return 1.0f / 30.0f; }

/* Task for spawn kind 1 (spawner_emit_particles): a particle grid actor built by
 * particle_grid_allocate_sphere from the key-4 spec at +0x268. State 1 runs until the first
 * particle countdown starts, state 2 until count_1FC reaches 0. */
void spawned_particle_grid_task(SpawnedParticleGridTaskTask *task)
{
    SpawnedParticleGridTaskActor *actor;
    SpawnedParticleGridTaskSpec *spec;
    SpawnedParticleGridTaskOwner *owner;
    SpawnedParticleGridTaskList *list;
    SpawnedParticleGridTaskEntry *entry;
    s32 index;

    actor = task->actor_24;
    if ((task->parent_08->flags_18 & 0x40) == 0) {
        owner = task->parent_08->owner_24;
    } else {
        owner = 0;
        task->state_19 = 0xFF;
    }
    switch (task->state_19) {
    case 0:
        spec = actor->spec_268;
        actor->value_060 = spec->base_00 + spec->range_04 * (lbl_80349270 * game_rand());
        actor->value_250 = spec->value_08;
        actor->value_24C = spec->value_0C;
        actor->value_254 = spec->value_10;
        actor->resource_23C = spec->resource_14;
        actor->count_1FC = spec->count_18;
        actor->value_200 = spec->value_1A;
        actor->value_202 = spec->value_1C;
        actor->value_204 = spec->value_1E;
        /* allocates motion_25C/positions_260; may leave them null */
        particle_grid_allocate_sphere(actor);
        list = actor->node_1C8->list_14;
        if (list->count_00 > 1) {
            index = (s32)((0.2f + list->count_00) * (lbl_80349270 * game_rand()));
            if ((s32)list->count_00 > index) {
                entry = list->entries_04[index];
            } else {
                entry = 0;
            }
            if (entry != 0) {
                actor->value_0E4 = entry->value_00;
            }
        }
        if ((owner->flags_22C & 1) != 0) {
            actor->handle_1B8 = ground_probe_state_new(0xFFFF, 0xFFFF, 1);
        } else {
            actor->handle_1B8 = 0;
        }
        actor->anchor_104[0] = actor->position_038[0];
        actor->anchor_104[1] = actor->position_038[1];
        actor->anchor_104[2] = actor->position_038[2];
        task->state_19 = 1;
        break;
    case 1:
        particle_grid_move_and_release(actor);
        particle_grid_move_draw(actor);
        /* no null check on motion_25C (see PORTING) */
        if (actor->motion_25C->countdown_0C > 0) {
            task->state_19 = 2;
        }
        actor->anchor_104[0] = actor->position_038[0];
        actor->anchor_104[1] = actor->position_038[1];
        actor->anchor_104[2] = actor->position_038[2];
        break;
    case 2:
        particle_grid_move_and_release(actor);
        if (-1.0f < actor->timer_01C) {
            actor->timer_01C -= (1.0f / 30.0f);
        }
        if (actor->count_1FC <= 0) {
            task->state_19 = 0xFF;
        } else {
            particle_grid_move_draw(actor);
        }
        break;
    case 0xFE:
        break;
    /* release: particle arrays, owner live count, handle, task */
    default:
        if (actor->motion_25C != 0) {
            arena_free_list0_clone(actor->motion_25C);
        }
        if (owner != 0) {
            owner->count_202--;
        }
        actor->node_1C8 = 0;
        if (actor->handle_1B8 != 0) {
            arena_free_list0_clone(actor->handle_1B8);
            actor->handle_1B8 = 0;
        }
        route_task_release(task);
        break;
    }
}
