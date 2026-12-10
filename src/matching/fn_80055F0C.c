#pragma fp_contract on
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef struct {
    float x, y, z;
} Vec3;
typedef struct Config {
    u8 unknown00[8];
    u32 model;
    u8 unknown0C[4];
    u32 flags;
    s16 start, end, fade_out, fade_in;
    float scale, limit, step;
    s16 attachment;
    u8 unknown2A[0x104];
    s16 count;
    float radius, height, height_range;
    u8 unknown13C[8];
    s16 opacity;
    u8 unknown146[2];
    Vec3 origin;
    float oscillation, angle_step;
} Config;
typedef struct {
    s16 frame;
    u8 unknown02[2];
    void *owner, *attachment;
    u8 opacity, fade_out, fade_in, unknown0F;
    u8 unknown10[12];
    s16 texture_frame;
    u8 unknown1E[2];
    Vec3 *positions;
    float *angles;
    float scale;
    Config *config;
} State;
typedef struct {
    u32 unknown00, frames;
} Texture;
typedef struct {
    u8 unknown00[8];
    Texture *texture;
    u8 unknown0C[0x10];
    Vec3 position;
    u8 unknown28[0x24];
    State *state;
} Payload;
typedef struct {
    u8 unknown00[0x18];
    u8 flags, phase;
    u8 unknown1A[10];
    Payload *payload;
} Task;
typedef struct {
    u8 unknown00[0x1C4];
    int count;
} Globals;
typedef struct {
    u32 words[10];
} Context;
extern Globals battle_state;
extern const float lbl_803487D8, lbl_803487F4, lbl_803487F0, lbl_803487F8, lbl_803487FC,
    lbl_80348800;
extern void arena_allocate_filled(void *, int, int), battle_mld_add_reference(u32), battle_mld_file_id_release(u32);
extern void battle_effect_attachment_matrix_create(u32, void *, s16, void *), battle_effect_attachment_matrix_free(u32, void *, s16, void *);
extern int game_rand(void);
extern void vector_z_rotate_by_mode(Vec3 *, int, float, float, float);
extern void battle_object_local_to_world(Vec3 *, Vec3 *, void *), battle_point_transform_optional(Vec3 *, Vec3 *, void *);
extern float angle_sine_16bit(int);
extern void draw_context_init_default(Context *), draw_context_pop(int);
extern int draw_context_push(Context *);
extern void render_texture_select_list(Texture *), battle_texture_list_select_clamped(Texture *, s16), deferred_open_recording_mode3(void);
extern void render_set_depth_test(int, int, int), primitive_begin_textured_points(s16, u32, int),
    primitive_draw_textured_points(Vec3 *, s16, float, float), primitive_end_textured_points(void), display_list_note_drawn(int),
    deferred_file_last_list(int, float);
extern void arena_free_list0_clone(void *), battle_command_task_abort_check(void *, u8 *);
void battle_command_particle_spr_task(Task *task) {
    Payload *payload = task->payload;
    State *state = payload->state;
    Vec3 position;
    Context context;
    s16 i;
    u32 color;
    switch (task->phase) {
    case 0:
        arena_allocate_filled(&state->positions, state->config->count * sizeof(Vec3), 0);
        if (state->config->oscillation != lbl_803487D8)
            arena_allocate_filled(&state->angles, state->config->count * sizeof(float), 0);
        battle_mld_add_reference(state->config->model);
        battle_effect_attachment_matrix_create(state->config->flags, state->owner, state->config->attachment,
                    &state->attachment);
        task->phase = 1;
        break;
    case 1:
        if (state->frame < state->config->start)
            break;
        task->phase = 2;
        if (state->config->opacity == 0 || state->config->opacity > 255)
            state->config->opacity = 255;
        state->opacity = state->config->opacity;
        state->fade_out = state->opacity / state->config->fade_out;
        if (state->config->fade_in != 0) {
            state->fade_in = state->opacity / state->config->fade_in;
            state->opacity = 0;
        }
        state->scale = state->config->scale;
        break;
    case 2:
        for (i = 0; i < state->config->count; i++) {
            float radius = state->config->radius * (lbl_803487F4 * game_rand());
            vector_z_rotate_by_mode(&position, 0, lbl_803487D8, lbl_803487F0 * (lbl_803487F4 * game_rand()),
                        radius);
            state->positions[i].x = position.x + state->config->origin.x;
            state->positions[i].y = state->config->height +
                                    state->config->height_range * (lbl_803487F4 * game_rand());
            state->positions[i].z = position.z + state->config->origin.z;
            state->angles[i] = lbl_803487F0 * (lbl_803487F4 * game_rand());
            position.x = state->positions[i].x;
            position.y = state->positions[i].y;
            position.z = state->positions[i].z;
            if (state->attachment == 0) {
                switch (state->config->flags & 15) {
                case 0:
                    battle_object_local_to_world(&position, &payload->position, state->owner);
                    state->positions[i].x = payload->position.x;
                    state->positions[i].y = payload->position.y;
                    state->positions[i].z = payload->position.z;
                    break;
                }
            } else {
                battle_point_transform_optional(&position, &payload->position, state->attachment);
                state->positions[i].x = payload->position.x;
                state->positions[i].y = payload->position.y;
                state->positions[i].z = payload->position.z;
            }
        }
        task->phase = 3;
    case 3:
        if (state->config->end >= 0 && state->frame >= state->config->end) {
            task->phase = 250;
            break;
        }
        if (state->frame >= state->config->end - state->config->fade_out) {
            if (state->opacity >= state->fade_out)
                state->opacity -= state->fade_out;
            else {
                state->opacity = 0;
                task->phase = 250;
            }
        }
        if (state->frame < state->config->start + state->config->fade_in) {
            if (state->opacity + state->fade_in < state->config->opacity)
                state->opacity += state->fade_in;
            else
                state->opacity = state->config->opacity;
        }
        state->scale += state->config->step;
        if (state->scale >= state->config->limit)
            state->scale = state->config->limit;
        if (state->config->oscillation != lbl_803487D8) {
            for (i = 0; i < state->config->count; i++) {
                state->positions[i].x += state->config->oscillation *
                                         angle_sine_16bit((int)(lbl_803487F8 * state->angles[i]));
                state->angles[i] += state->config->angle_step;
                if (state->angles[i] > lbl_803487F0)
                    state->angles[i] = lbl_803487D8;
            }
        }
        draw_context_init_default(&context);
        if (state->config->flags & 0x20000000) {
            context.words[7] = 8;
            context.words[8] = 10;
        }
        if (draw_context_push(&context)) {
            color = 0xFFFFFF00 | state->opacity;
            state->texture_frame++;
            if (state->texture_frame >= payload->texture->frames)
                state->texture_frame = 0;
            render_texture_select_list(payload->texture);
            battle_texture_list_select_clamped(payload->texture, state->texture_frame);
            deferred_open_recording_mode3();
            render_set_depth_test(1, 3, 0);
            primitive_begin_textured_points(state->texture_frame, color, 1);
            primitive_draw_textured_points(state->positions, state->config->count, lbl_803487FC + state->scale,
                        state->scale);
            primitive_end_textured_points();
            render_set_depth_test(1, 3, 1);
            display_list_note_drawn(1);
            deferred_file_last_list(7, lbl_80348800);
            display_list_note_drawn(0);
            draw_context_pop(0);
        }
        break;
    case 249:
    case 250:
        arena_free_list0_clone(state->positions);
        if (state->angles)
            arena_free_list0_clone(state->angles);
        battle_effect_attachment_matrix_free(state->config->flags, state->owner, state->config->attachment,
                    &state->attachment);
        battle_mld_file_id_release(state->config->model);
        arena_free_list0_clone(state);
        task->flags |= 0x40;
        battle_state.count--;
        return;
    }
    state->frame++;
    battle_command_task_abort_check(state->config, &task->phase);
}
