typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef struct Config {
    u8 pad00[8];
    void *model;
    u8 pad0C[8];
    s16 start, jitter, end, fade_in, fade_out, count, step;
    u8 pad22[0x12];
    float scale, limit, delta;
    s16 render;
    u8 pad42[0x104];
    s16 groups;
    float radius, height, radius_jitter, height_jitter, first, second;
} Config;
typedef struct {
    u8 pad00[0xC];
    Config *config;
} Request;
typedef struct State {
    s16 frame, start, end;
    u8 pad06[2];
    float radius, height;
    s16 render;
    u8 pad12[2];
    float scale, limit, delta;
    s16 counter;
    u8 pad22[2];
    void *owner;
    u8 pad28[8];
    float interpolation, angle, velocity;
    s16 transform;
    u8 pad3E[2];
    Config *config;
} State;
typedef struct {
    u8 bytes[0x4C];
} Snapshot;
typedef struct {
    Snapshot snapshot;
    State *state;
    u32 model;
    int marker;
} Payload;
typedef struct Task {
    u8 pad00[0x24];
    Payload *payload;
} Task;
typedef struct {
    u8 pad00[0x1C4];
    int count;
} Globals;
extern Globals battle_state;
extern void *task_layer4;
extern char battle_task_null_message[], battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *, void *), game_rand(void);
extern void battle_model_reference_load_by_id(void *, Snapshot *), battle_command_rising_particles_task(Task *);
extern Task *task_set_task(void *, void (*)(Task *));
extern void debug_print_compiled_out(const char *, ...), arena_allocate_filled(void *, int, int);
int battle_command_upsmoke_sp_start(Request *request, Task *owner)
{
    Config *config = request->config;
    if (battle_command_params_apply_to_actor(config, owner->payload->state) != 0) {
        Snapshot snapshot;
        s16 group, index, offset;
        float radius, height, interpolation, scale, angle;
        u8 render;
        battle_model_reference_load_by_id(config->model, &snapshot);
        for (group = 0; group < config->groups; group++) {
            if (config->jitter != 0)
                offset = game_rand() % config->jitter;
            else
                offset = 0;
            radius = config->radius_jitter * ((1.0f / 32768.0f) * game_rand());
            height = config->height_jitter * ((1.0f / 32768.0f) * game_rand());
            interpolation = (1.0f / 32768.0f) * game_rand();
            scale = (1.0f / 32768.0f) * game_rand();
            angle = (1.0f / 32768.0f) * game_rand();
            if (scale < 0.8f)
                scale = 0.8f;
            if (config->render == 8)
                render = game_rand() % 4;
            else
                render = config->render;
            angle = 360.0f * angle;
            for (index = 0; index < config->count; index++) {
                Task *task = task_set_task(task_layer4, battle_command_rising_particles_task);
                Payload *payload;
                State *state;
                if (task == 0)
                    debug_print_compiled_out(battle_task_null_message);
                if ((u32)task & 0x1F)
                    debug_print_compiled_out(battle_task_misaligned_message);
                battle_state.count++;
                arena_allocate_filled(&task->payload, 0x58, 0);
                payload = task->payload;
                payload->snapshot = snapshot;
                arena_allocate_filled(&payload->state, 0x44, 0);
                state = payload->state;
                state->config = config;
                state->owner = owner;
                state->start = offset + config->step * index + config->start;
                state->end = offset + config->step * index + config->end;
                state->radius = config->radius + radius;
                state->height = config->height + height;
                state->interpolation = config->first - config->second;
                if (state->interpolation < 0.0f)
                    state->interpolation *= -1.0f;
                state->interpolation *= interpolation;
                if (config->first < config->second)
                    state->interpolation += config->first;
                else
                    state->interpolation += config->second;
                state->angle = angle;
                state->render = render;
                state->scale = config->scale * scale;
                state->limit = config->limit * scale;
                state->delta = config->delta * scale;
            }
        }
    } else
        return 0;
    return 1;
}
