typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SpawnedParticleTaskSpec {
    f32 base_00;
    f32 range_04;
    s16 count_08;
    u16 id_0A;
} SpawnedParticleTaskSpec;

typedef struct SpawnedParticleTaskEntry {
    u32 value_00;
} SpawnedParticleTaskEntry;

typedef struct SpawnedParticleTaskList {
    u32 count_00;
    SpawnedParticleTaskEntry *entries_04[1];
} SpawnedParticleTaskList;

typedef struct SpawnedParticleTaskNode {
    u8 pad_00[0x14];
    SpawnedParticleTaskList *list_14;
} SpawnedParticleTaskNode;

typedef struct SpawnedParticleTaskActor {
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
    u8 pad_110[0x70];
    s32 count_180;
    u8 pad_184[0x34];
    void *handle_1B8;
    u8 pad_1BC[0x0C];
    SpawnedParticleTaskNode *node_1C8;
    u8 pad_1CC[0x9C];
    SpawnedParticleTaskSpec *spec_268;
} SpawnedParticleTaskActor;

typedef struct SpawnedParticleTaskOwner {
    u8 pad_000[0x202];
    s16 count_202;
    u8 pad_204[0x28];
    u16 flags_22C;
} SpawnedParticleTaskOwner;

typedef struct SpawnedParticleTaskParent {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x0B];
    SpawnedParticleTaskOwner *owner_24;
} SpawnedParticleTaskParent;

typedef struct SpawnedParticleTaskTask {
    u8 pad_00[0x08];
    SpawnedParticleTaskParent *parent_08;
    u8 pad_0C[0x0D];
    u8 state_19;
    u8 pad_1A[0x0A];
    SpawnedParticleTaskActor *actor_24;
} SpawnedParticleTaskTask;

extern f32 lbl_80349270;

extern s32 game_rand(void);
extern void *ground_probe_state_new(s32 arg0, s32 arg1, s32 arg2);
extern void particle_grid_move_draw(SpawnedParticleTaskActor *actor);
extern void arena_free_list0_clone(void *resource);
extern void route_task_release(SpawnedParticleTaskTask *task);

void spawned_particle_task(SpawnedParticleTaskTask *task)
{
    SpawnedParticleTaskActor *actor;
    SpawnedParticleTaskSpec *spec;
    SpawnedParticleTaskOwner *owner;
    SpawnedParticleTaskList *list;
    SpawnedParticleTaskEntry *entry;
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
        actor->count_180 = spec->count_08;
        if ((owner->flags_22C & 1) != 0) {
            actor->handle_1B8 = ground_probe_state_new(0xFFFF, spec->id_0A, 1);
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
        actor->anchor_104[0] = actor->position_038[0];
        actor->anchor_104[1] = actor->position_038[1];
        actor->anchor_104[2] = actor->position_038[2];
        task->state_19 = 1;
        break;
    case 1:
        particle_grid_move_draw(actor);
        actor->count_180--;
        if (actor->count_180 <= 0) {
            task->state_19 = 2;
        }
        actor->anchor_104[0] = actor->position_038[0];
        actor->anchor_104[1] = actor->position_038[1];
        actor->anchor_104[2] = actor->position_038[2];
        break;
    case 2:
        actor->timer_01C -= (1.0f / 30.0f);
        if (-1.0f > actor->timer_01C) {
            task->state_19 = 0xFF;
        } else {
            particle_grid_move_draw(actor);
        }
        break;
    case 0xFE:
        break;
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
