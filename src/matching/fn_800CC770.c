typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParticleSpawnerTaskTask ParticleSpawnerTaskTask;
typedef struct ParticleSpawnerTaskRoute ParticleSpawnerTaskRoute;
typedef struct ParticleSpawnerTaskSequence ParticleSpawnerTaskSequence;

struct ParticleSpawnerTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    ParticleSpawnerTaskRoute *route_24;
};

struct ParticleSpawnerTaskSequence {
    u8 pad_00[0x04];
    u16 value_04;
    u16 duration_06;
};

struct ParticleSpawnerTaskRoute {
    u8 pad_00[0x5C];
    f32 value_5C;
    u8 pad_60[0x04];
    f32 value_64;
    u8 pad_68[0x118];
    s32 value_180;
    u8 pad_184[0x68];
    s8 active_1EC;
    s8 mode_1ED;
    s8 minimum_1EE;
    s8 maximum_1EF;
    u8 pad_1F0[0x0C];
    s16 sequence_index_1FC;
    u8 pad_1FE[0x2E];
    u16 flags_22C;
    u8 pad_22E[0x32];
    ParticleSpawnerTaskSequence *sequence_260;
};

extern f32 lbl_80349270;
extern char particle_spawner_commands[];
extern s32 object_textures_register(ParticleSpawnerTaskRoute *route);
extern void object_commands_dispatch(ParticleSpawnerTaskTask *task, void *resource, s32 mode);
extern s32 actor_poll_sync_record(ParticleSpawnerTaskRoute *route);
extern s32 game_rand(void);
extern void spawner_emit_particles(ParticleSpawnerTaskTask *task, ParticleSpawnerTaskRoute *route);
extern void route_task_release_models(ParticleSpawnerTaskTask *task);

void particle_spawner_task(ParticleSpawnerTaskTask *task) {
    ParticleSpawnerTaskRoute *route = task->route_24;
    ParticleSpawnerTaskSequence *sequence;
    s32 result;

    switch (task->state_19) {
    case 0:
        object_textures_register(route);
        route->active_1EC = 1;
        route->mode_1ED = 3;
        object_commands_dispatch(task, particle_spawner_commands, 5);
        if (route->active_1EC != 1 && route->mode_1ED != 3) {
            route->value_64 = 0.0f;
            route->value_5C = 0.0f;
            result = actor_poll_sync_record(route);
            switch (result) {
            case 0:
                task->state_19 =
                    ((route->flags_22C & 2) != 0) ? 1 : 3;
                break;
            case 1:
                task->state_19 = 1;
                break;
            case 2:
                task->state_19 = 3;
                break;
            default:
                break;
            }
        } else {
            task->state_19 = 4;
        }
        break;
    case 1:
        sequence = route->sequence_260;
        if (sequence != 0) {
            route->sequence_index_1FC = 0;
            route->value_180 = sequence->value_04;
            if (sequence->duration_06 != 0) {
                route->value_180 +=
                    (s32)(sequence->duration_06 *
                          (lbl_80349270 * game_rand()));
            }
        } else {
            route->value_180 =
                route->minimum_1EE +
                (s32)(route->maximum_1EF *
                      (lbl_80349270 * game_rand()));
        }
        task->state_19 = 2;
        /* fall through */
    case 2:
        if (actor_poll_sync_record(route) == 2) {
            task->state_19 = 3;
        } else {
            spawner_emit_particles(task, route);
        }
        break;
    case 3:
        if (actor_poll_sync_record(route) == 1) {
            task->state_19 = 1;
        }
        break;
    case 4:
    case 0xFE:
        break;
    default:
        route_task_release_models(task);
        break;
    }
}
