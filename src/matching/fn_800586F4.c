#pragma fp_contract on
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef struct {
    float x, y, z;
} Vec3;
typedef struct Config Config;
typedef struct {
    s16 start,end,frame; u8 pad06[2]; float radius,height; s16 render; u8 pad12[2];
    float scale,limit,delta,interpolation; Vec3 fallback;
    s16 counter; u8 pad32[2]; void *owner;
    u8 opacity,fade_in,fade_out,pad3b; float angle,velocity;
    Vec3 pivot; s16 transform; u8 pad52[2]; Config *config;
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
    Vec3 rotation;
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
extern const float lbl_80348820, lbl_80348838, lbl_8034883C, lbl_80348830, lbl_80348834,
    lbl_80348844, lbl_80348840, lbl_80348814;
extern void battle_mld_add_reference(u32), battle_mld_file_id_release(u32), battle_vector_copy(void *, void *),
    battle_object_local_to_world(void *, void *, void *), battle_actor_transform_point_by_record(void *, void *, void *),
    battle_character_transform_point(void *, void *, void *);
extern void battle_camera_offset_from_two_points(Vec3 *, Vec3 *, Vec3 *, float, float);
extern int game_rand(void), battle_render_get_submit_flags(void), battle_effect_flags_to_render_mode(u32);
extern void battle_render_set_submit_flags(int), arena_free_list0_clone(void *), battle_command_task_abort_check(void *, u8 *);
extern float angle_sine_16bit(int);
extern s16 battle_effect_keyframe_value(s16, void *, s16, s16);
extern void battle_effect_draw_quad(int, Payload *, s16, float, void *, s16, int);
typedef struct Color { u8 red; u8 green; u8 blue; u8 alpha; } Color;
typedef struct RenderState { u32 values[10]; } RenderState;
typedef struct EffectPacket {
    u32 header; Vec3 position; Vec3 direction;
    u32 field_1c; u32 field_20; u32 field_24;
    float lower; float upper; void *resource; s16 count;
    unsigned short state_36; u32 state_38;
    Color colors[4]; void *owner;
} EffectPacket;

extern void *memset(void *, int, u32);
extern void draw_context_init_default(RenderState *);
extern int draw_context_push(RenderState *), draw_context_pop(void *);
extern void point_rotate_about_pivot_by_angles(Vec3 *,Vec3 *,Vec3 *,Vec3 *,void *);
extern void battle_camera_copy_eye(Vec3 *);
extern void battle_draw_camera_facing_quad(EffectPacket *,s16,void *,int);
void battle_rising_rotated_particle_task(Task *task) {
    Payload *payload = task->payload;
    State *state = payload->state;
    float saved_y = lbl_80348820;
    float direction;
    int variant;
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
            battle_vector_copy(&low, &high);
            break;
        case 4:
            battle_actor_transform_point_by_record(&state->config->position, &low, state->owner);
            battle_vector_copy(&low, &high);
            break;
        case 5:
            battle_character_transform_point(&state->config->position, &low, state->owner);
            battle_vector_copy(&low, &high);
            break;
        default:
            battle_vector_copy(&state->fallback, &low);
            battle_vector_copy(&low, &high);
            break;
        }
        battle_vector_copy(&low, &state->pivot);
        state->pivot.y += state->height;
        low.z -= state->radius;
        high.z += state->radius;
        low.y += state->height;
        high.y += state->height;
        battle_camera_offset_from_two_points(&payload->position, &low, &high, state->interpolation,
                    state->angle);
        state->angle = lbl_80348830 * (lbl_80348834 * game_rand());
        state->velocity = state->config->speed_y;
        task->phase = 3;
        break;
    case 3:
        if (state->end >= 0 && state->frame >= state->end) {
            task->phase = 250;
            break;
        }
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
            }
            state->scale += state->delta;
            if (state->scale >= state->limit)
                state->scale = state->limit;
            direction = lbl_80348838;
            if (lbl_80348834 * game_rand() >= lbl_80348840)
                direction *= lbl_8034883C;
            payload->position.x +=
                direction * (state->config->jitter_x * (lbl_80348834 * game_rand()));
            payload->position.y += state->velocity;
            if (lbl_80348834 * game_rand() >= lbl_80348840)
                direction *= lbl_8034883C;
            payload->position.z +=
                direction * (state->config->jitter_z * (lbl_80348834 * game_rand()));
            state->velocity += state->config->acceleration;
            if (state->config->oscillation != lbl_80348820) {
                saved_y = payload->position.y;
                payload->position.y += state->config->oscillation *
                                       angle_sine_16bit((int)(lbl_80348844 * state->angle));
                state->angle += state->config->angle_step;
                if (state->angle > lbl_80348830)
                    state->angle = lbl_80348820;
            }
            {
                RenderState render;
                EffectPacket packet;
                Vec3 point;
                draw_context_init_default(&render);
                if (state->config->flags & 0x20000000) {
                    render.values[7] = 8; render.values[8] = 10;
                }
                variant = battle_effect_flags_to_render_mode(state->config->flags);
                if (draw_context_push(&render)) {
                    memset(&packet, 0, sizeof(packet));
                    packet.state_38 = 0;
                    packet.lower = state->scale;
                    packet.upper = state->scale;
                    packet.owner = *(void **)((u8 *)payload + 8);
                    packet.count = state->transform;
                    if ((u32)packet.count >= *(u32 *)((u8 *)packet.owner + 4)) packet.count = 0;
                    battle_vector_copy(&payload->position, &point);
                    point_rotate_about_pivot_by_angles(&point, &state->pivot, &state->config->rotation, &packet.position, state->owner);
                    battle_camera_copy_eye(&packet.direction);
                    packet.colors[0].red = 255;
                    packet.colors[0].green = 255;
                    packet.colors[0].blue = 255;
                    packet.colors[0].alpha = 255;
                    packet.colors[0].red = state->opacity;
                    packet.colors[1].red = 255;
                    packet.colors[1].green = 255;
                    packet.colors[1].blue = 255;
                    packet.colors[1].alpha = 255;
                    packet.colors[1].red = state->opacity;
                    packet.colors[2].red = 255;
                    packet.colors[2].green = 255;
                    packet.colors[2].blue = 255;
                    packet.colors[2].alpha = 255;
                    packet.colors[2].red = state->opacity;
                    packet.colors[3].red = 255;
                    packet.colors[3].green = 255;
                    packet.colors[3].blue = 255;
                    packet.colors[3].alpha = 255;
                    packet.colors[3].red = state->opacity;
                    state->transform = battle_effect_keyframe_value(state->counter, (u8 *)state->config + 0x42, state->config->transform_start, state->config->transform_end);
                    battle_draw_camera_facing_quad(&packet, state->render, 0, variant);
                    draw_context_pop(0);
                }
            }
            if (state->config->oscillation != lbl_80348820)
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
