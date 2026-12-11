typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SpawnedFallingParticleTaskSpec {
    f32 base_00;
    f32 range_04;
    f32 x_08;
    f32 z_0C;
    s16 count_10;
    u16 id_12;
} SpawnedFallingParticleTaskSpec;

typedef struct SpawnedFallingParticleTaskEntry {
    u32 value_00;
} SpawnedFallingParticleTaskEntry;

typedef struct SpawnedFallingParticleTaskList {
    u32 count_00;
    SpawnedFallingParticleTaskEntry *entries_04[1];
} SpawnedFallingParticleTaskList;

typedef struct SpawnedFallingParticleTaskNode {
    u8 pad_00[0x14];
    SpawnedFallingParticleTaskList *list_14;
} SpawnedFallingParticleTaskNode;

typedef struct SpawnedFallingParticleTaskActor {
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
    SpawnedFallingParticleTaskNode *node_1C8;
    u8 pad_1CC[0x80];
    f32 value_24C;
    u8 pad_250[0x18];
    SpawnedFallingParticleTaskSpec *spec_268;
} SpawnedFallingParticleTaskActor;

typedef struct SpawnedFallingParticleTaskOwner {
    u8 pad_000[0x202];
    s16 count_202;
    u8 pad_204[0x28];
    u16 flags_22C;
} SpawnedFallingParticleTaskOwner;

typedef struct SpawnedFallingParticleTaskParent {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x0B];
    SpawnedFallingParticleTaskOwner *owner_24;
} SpawnedFallingParticleTaskParent;

typedef struct SpawnedFallingParticleTaskTask {
    u8 pad_00[0x08];
    SpawnedFallingParticleTaskParent *parent_08;
    u8 pad_0C[0x0D];
    u8 state_19;
    u8 pad_1A[0x0A];
    SpawnedFallingParticleTaskActor *actor_24;
} SpawnedFallingParticleTaskTask;

extern f32 lbl_80349270;
extern const f32 lbl_80349260;

extern s32 game_rand(void);
extern void *ground_probe_state_new(s32 arg0, s32 arg1, s32 arg2);
extern void falling_particle_move(SpawnedFallingParticleTaskActor *actor);
extern s32 fade_layer_object_shown(SpawnedFallingParticleTaskActor *actor);
extern void route_object_draw_plain_wrapped(SpawnedFallingParticleTaskActor *actor);
extern void arena_free_list0_clone(void *resource);
extern void route_task_release(SpawnedFallingParticleTaskTask *task);

/* Matching-only literal ordering: place the signed-conversion bias before
 * the three float literals, as in the shared retail pool at 0x80349278.
 * The configured relinker discards this helper and the duplicate pool;
 * the target uses the existing retail constants through proven aliases. */
static double order_sdata2(void)
{
    return 4503601774854144.0;
}

/* Task for spawn kind 2 (spawner_emit_particles): the actor is a copy of the spawner
 * and spec_268 its key-5 payload. State 0 sets up from the spec, 1 moves
 * for count frames, 2 fades the timer to -1, anything else releases. */
void spawned_falling_particle_task(SpawnedFallingParticleTaskTask *task)
{
    SpawnedFallingParticleTaskActor *actor;
    SpawnedFallingParticleTaskSpec *spec;
    SpawnedFallingParticleTaskOwner *owner;
    SpawnedFallingParticleTaskList *list;
    SpawnedFallingParticleTaskEntry *entry;
    s32 index;

    actor = task->actor_24;
    if ((task->parent_08->flags_18 & 0x40) == 0) {
        owner = task->parent_08->owner_24;
    } else {
        owner = 0;
        task->state_19 = 0xFF;
    }
    switch (task->state_19) {
    /* setup: random base + range * rand() / 32768 */
    case 0:
        spec = actor->spec_268;
        actor->value_15C = actor->value_060 = spec->base_00 + spec->range_04 * (lbl_80349270 * game_rand());
        actor->value_158 = spec->x_08;
        actor->value_160 = spec->z_0C;
        actor->value_24C = lbl_80349260;
        actor->count_180 = spec->count_10;
        /* spawner flag bit 0: allocate a handle */
        if ((owner->flags_22C & 1) != 0) {
            actor->handle_1B8 = ground_probe_state_new(0xFFFF, spec->id_12, 1);
        } else {
            actor->handle_1B8 = 0;
        }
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
        actor->value_110 = 0;
        actor->anchor_104[0] = actor->position_038[0];
        actor->anchor_104[1] = actor->position_038[1];
        actor->anchor_104[2] = actor->position_038[2];
        task->state_19 = 1;
        break;
    case 1:
        falling_particle_move(actor);
        actor->count_180--;
        if (actor->count_180 <= 0) {
            task->state_19 = 2;
        }
        actor->anchor_104[0] = actor->position_038[0];
        actor->anchor_104[1] = actor->position_038[1];
        actor->anchor_104[2] = actor->position_038[2];
        break;
    /* fade out over 1/30 steps, end below -1.0 */
    case 2:
        actor->timer_01C -= (1.0f / 30.0f);
        if (-1.0f > actor->timer_01C) {
            task->state_19 = 0xFF;
        } else {
            if (fade_layer_object_shown(actor) != 0) {
                route_object_draw_plain_wrapped(actor);
            }
        }
        break;
    case 0xFE:
        break;
    /* release: owner live count, handle, task */
    default:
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
