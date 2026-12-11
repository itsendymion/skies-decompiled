typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct RoutePathParticlesSpawnTask {
    char pad_00[0x24];
    void *payload_24;
} RoutePathParticlesSpawnTask;

typedef struct RoutePathParticlesSpawnObject {
    char pad_00[0x180];
    s32 timer_180;
    char pad_184[0x04];
    u32 flags_188;
    char pad_18C[0x70];
    s16 interval_1FC;
    s16 jitter_1FE;
    s16 base_200;
    s16 spread_202;
    s16 used_204;
    s16 max_206;
} RoutePathParticlesSpawnObject;

extern const f32 lbl_80349A00;

extern s32 game_rand(void);
extern RoutePathParticlesSpawnTask *route_actor_task_spawn(void *owner, void (*callback)(void *));
extern void words_copy_block(void *payload, RoutePathParticlesSpawnObject *object, s32 size);
extern void route_path_particle(void *task);

void route_path_particles_spawn(void *owner, RoutePathParticlesSpawnObject *object)
{
    s32 slots;
    s32 remaining;
    s16 base;
    RoutePathParticlesSpawnTask *task;

    if (object->flags_188 & 0x10) {
        object->timer_180--;
        if (object->timer_180 <= 0) {
            base = object->base_200;
            remaining = (s32)((f32)object->spread_202 * (lbl_80349A00 * (f32)game_rand()) + (f32)base);
            slots = object->max_206 - object->used_204;
            while (remaining-- > 0 && slots-- > 0) {
                task = route_actor_task_spawn(owner, route_path_particle);
                if (task != 0) {
                    words_copy_block(task->payload_24, object, 0x270);
                    object->used_204++;
                }
            }
            object->timer_180 = object->interval_1FC;
            if (object->jitter_1FE != 0) {
                object->timer_180 = (s32)((f32)object->jitter_1FE * (lbl_80349A00 * (f32)game_rand()) + (f32)object->timer_180);
            }
        }
    }
}
