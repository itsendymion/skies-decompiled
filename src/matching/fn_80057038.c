#pragma fp_contract on
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef struct {
    float x, y, z;
} Vec3;
typedef struct Config Config;
typedef struct {
    s16 frame, start, end;
    u8 pad06[2];
    float radius, height;
    s16 render;
    u8 pad12[2];
    float scale, limit, delta;
    s16 counter;
    u8 pad22[2];
    void *owner;
    u8 pad28[4];
    u8 opacity, fade_in, fade_out, pad2F;
    float interpolation, angle, velocity;
    s16 transform;
    u8 pad3E[2];
    Config *config;
} State;
struct Config {
    u8 pad00[8];
    u32 model;
    u8 pad0C[4];
    u32 flags;
    u8 pad14[6];
    s16 fade_in, fade_out;
    u8 pad1E[6];
    float acceleration, jitter_x, speed_y, jitter_z;
    u8 pad34[0x10E];
    s16 transform_start, transform_end;
    u8 pad146[0x1A];
    s16 opacity;
    u8 pad162[2];
    Vec3 position;
    float oscillation, angle_step;
};
typedef struct {
    u8 pad00[0x1C];
    Vec3 position;
    u8 pad28[0xC];
    float scale;
    u8 pad38[0x14];
    State *state;
    u32 model;
    int marker;
} Payload;
typedef struct {
    u8 pad00[0x18];
    u8 flags, phase;
    u8 pad1A[0xA];
    Payload *payload;
} Task;
typedef struct {
    u8 pad[0x1C4];
    int count;
} Globals;
extern Globals battle_state;
extern const float lbl_803487D8, lbl_803487DC, lbl_803487E0, lbl_803487F0, lbl_803487F4,
    lbl_803487F8, lbl_80348810, lbl_80348814;
extern void battle_mld_add_reference(u32), battle_mld_file_id_release(u32), battle_vector_copy(void *, void *),
    battle_object_local_to_world(void *, void *, void *), battle_actor_transform_point_by_record(void *, void *, void *),
    battle_character_transform_point(void *, void *, void *);
extern void battle_camera_offset_from_two_points(Vec3 *, Vec3 *, Vec3 *, float, float);
extern int game_rand(void), battle_render_get_submit_flags(void), battle_effect_flags_to_render_mode(u32);
extern void battle_render_set_submit_flags(int), arena_free_list0_clone(void *), battle_command_task_abort_check(void *, u8 *);
extern float angle_sine_16bit(int);
extern s16 battle_effect_keyframe_value(s16, void *, s16, s16);
extern void battle_effect_draw_quad(int, Payload *, s16, float, void *, s16, int);
void battle_command_rising_particles_task(Task *task) {
    Payload *payload = task->payload;
    State *state = payload->state;
    float saved_y = lbl_803487D8;
    float direction;
    int variant, saved_render;
    Vec3 low, high;
    switch (task->phase) {
    case 0:
        battle_mld_add_reference(state->config->model);
        task->phase = 1;
        task->payload->model = state->config->model;
        task->payload->marker = -1;
    case 1:
        if (state->frame < state->start)
            break;
        if (state->config->opacity == 0 || state->config->opacity > 255)
            state->config->opacity = 255;
        state->opacity = state->config->opacity;
        state->fade_out = state->opacity / state->config->fade_out;
        if (state->config->fade_in != 0) {
            state->fade_in = state->opacity / state->config->fade_in;
            state->opacity = 0;
        }
        switch (state->config->flags & 15) {
        case 1:
            battle_vector_copy(&state->config->position, &low);
            battle_vector_copy(&state->config->position, &high);
            break;
        case 0:
            battle_object_local_to_world(&state->config->position, &low, state->owner);
            battle_object_local_to_world(&state->config->position, &high, state->owner);
            break;
        case 4:
            battle_actor_transform_point_by_record(&state->config->position, &low, state->owner);
            battle_actor_transform_point_by_record(&state->config->position, &high, state->owner);
            break;
        case 5:
            battle_character_transform_point(&state->config->position, &low, state->owner);
            battle_character_transform_point(&state->config->position, &high, state->owner);
            break;
        }
        low.z -= state->radius;
        high.z += state->radius;
        low.y += state->height;
        high.y += state->height;
        battle_camera_offset_from_two_points(&payload->position, &low, &high, state->interpolation,
                    state->angle);
        state->angle = lbl_803487F0 * (lbl_803487F4 * game_rand());
        state->velocity = state->config->speed_y;
        task->phase = 3;
        break;
    case 3:
        if (state->end >= 0 && state->frame >= state->end) {
            task->phase = 250;
        } else {
            if (state->frame >= state->end - state->config->fade_out) {
                if (state->opacity >= state->fade_out)
                    state->opacity -= state->fade_out;
                else {
                    state->opacity = 0;
                    task->phase = 250;
                }
            }
            if (state->frame < state->start + state->config->fade_in) {
                if (state->opacity + state->fade_in < state->config->opacity)
                    state->opacity += state->fade_in;
                else
                    state->opacity = state->config->opacity;
            } else if (state->frame == state->start + state->config->fade_in)
                state->opacity = state->config->opacity;
            state->scale += state->delta;
            if (state->scale >= state->limit)
                state->scale = state->limit;
            direction = lbl_803487DC;
            if (lbl_803487F4 * game_rand() >= lbl_80348810)
                direction *= lbl_803487E0;
            payload->position.x +=
                direction * (state->config->jitter_x * (lbl_803487F4 * game_rand()));
            payload->position.y += state->velocity;
            if (lbl_803487F4 * game_rand() >= lbl_80348810)
                direction *= lbl_803487E0;
            payload->position.z +=
                direction * (state->config->jitter_z * (lbl_803487F4 * game_rand()));
            state->velocity += state->config->acceleration;
            if (state->config->oscillation != lbl_803487D8) {
                saved_y = payload->position.y;
                payload->position.y += state->config->oscillation *
                                       angle_sine_16bit((int)(lbl_803487F8 * state->angle));
                state->angle += state->config->angle_step;
                if (state->angle > lbl_803487F0)
                    state->angle = lbl_803487D8;
            }
            variant = 0;
            if (task->payload->model == 0x170175) {
                saved_render = battle_render_get_submit_flags();
                battle_render_set_submit_flags(0x4000);
            }
            state->transform = battle_effect_keyframe_value(state->counter, (u8 *)state->config + 0x42,
                                           state->config->transform_start,
                                           state->config->transform_end);
            if (state->config->flags & 0x20000000)
                variant = 1;
            if (state->transform < 0)
                state->transform = 0;
            payload->scale = state->scale;
            battle_effect_draw_quad(variant, payload, state->transform,
                        lbl_803487E0 + (float)state->opacity / lbl_80348814, 0,
                        state->render, battle_effect_flags_to_render_mode(state->config->flags));
            if (payload->model == 0x170175)
                battle_render_set_submit_flags(saved_render);
            if (state->config->oscillation != lbl_803487D8)
                payload->position.y = saved_y;
        }
        state->counter++;
        break;
    case 249:
    case 250:
        battle_mld_file_id_release(state->config->model);
        arena_free_list0_clone(state);
        task->flags |= 0x40;
        battle_state.count--;
        return;
    }
    state->frame++;
    battle_command_task_abort_check(state->config, &task->phase);
}
