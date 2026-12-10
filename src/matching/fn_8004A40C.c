typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct EffectState EffectState;

/* Sequencer block driven by battle_command_task_abort_check followed by the effect flags word:
 * bits 0-3 select the position source, 0x04000000 forces direct rendering,
 * 0x08000000 clamps the animation phase, 0x20000000 selects the direct variant.
 */
typedef struct EffectHeader {
    u8 sequence_00[0x10];
    u32 flags_10;
} EffectHeader;

typedef struct EffectAnimation {
    u32 pad_00;
    u32 frame_count_04;
} EffectAnimation;

typedef struct EffectModel {
    u8 pad_00[0x08];
    void *resource_08;
    u8 registry_0C[0x04];
} EffectModel;

typedef struct EffectCommon {
    void *object_00;
    void *context_04;
    void *resource_08;
    EffectAnimation *animation_0C;
    EffectModel *model_10;
    u8 pad_14[0x02];
    s16 model_index_16;
    u8 pad_18[0x04];
    Vec3f position_1C;
    s32 angle_28[3];
    Vec3f scale_34;
    u8 pad_40[0x04];
    u8 output_44;
    u8 pad_45[0x07];
} EffectCommon;

typedef struct EffectPayload {
    EffectCommon common_00;
    EffectState *state_4C;
    void *resource_50;
    s32 marker_54;
} EffectPayload;

typedef struct EffectTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    EffectPayload *payload_24;
} EffectTask;

typedef struct OwnerState {
    u8 pad_000[0xF0];
    s32 flags_F0;
    u8 pad_0F4[0xF8];
    s32 flags_1EC;
} OwnerState;

typedef struct OwnerPayload {
    u8 pad_00[0x4C];
    OwnerState *state_4C;
} OwnerPayload;

typedef struct EffectOwner {
    u8 pad_00[0x24];
    OwnerPayload *payload_24;
} EffectOwner;

struct EffectState {
    s16 frame_00;
    s16 count_02;
    f32 angle_04;
    EffectOwner *owner_08;
    void *attachment_0C;
    f32 fade_10;
    s16 computed_14;
    u8 pad_16[0x02];
    f32 phase_18;
    Vec3f position_1C;
    void *handle_28;
    EffectHeader header_2C;
    s16 start_40;
    s16 motion_start_42;
    s16 duration_44;
    s16 fade_start_46;
    s16 fade_in_48;
    s16 fade_out_4A;
    s16 parameter_4C;
    u8 pad_4E[0x02];
    Vec3f base_50;
    Vec3f initial_angle_5C;
    Vec3f initial_scale_68;
    u8 transform_74[0x100];
    s16 transform_start_174;
    s16 transform_end_176;
    f32 angle_step_178;
    Vec3f angle_step_17C;
    f32 scale_188;
    s16 pair_18C[2];
    f32 phase_step_190;
    s16 angle_start_194;
    s16 angle_end_196;
    s16 spawn_interval_198;
    s16 child_duration_19A;
    s16 render_value_19C;
    s16 owner_flag_mode_19E;
};

/* Initial block copied into a spawned battle_trail_copy_task child at offset 0x18. */
typedef struct ChildInit {
    EffectHeader header_00;
    Vec3f base_14;
    f32 fade_20;
    s16 computed_24;
    u8 pad_26[0x02];
    f32 phase_28;
    s16 render_value_2C;
    u8 pad_2E[0x02];
} ChildInit;

typedef struct ChildState {
    s16 frame_00;
    s16 start_02;
    s16 duration_04;
    u8 pad_06[0x02];
    f32 fade_step_08;
    EffectOwner *owner_0C;
    void *attachment_10;
    u32 handle_14;
    ChildInit init_18;
} ChildState;

typedef struct Globals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} Globals;

typedef struct RenderContext {
    u32 words[10];
} RenderContext;

extern Globals battle_state;
extern Vec3f battle_orbit_direction;

extern void battle_effect_attachment_matrix_create(u32 flags, void *context, s16 parameter, void *destination);
extern void battle_effect_attachment_matrix_free(u32 flags, void *context, s16 parameter, void *destination);
extern void battle_character_aim_at_last_node(void *source, void *destination, void *context);
extern void battle_object_local_to_world(void *source, void *destination, void *context);
extern void battle_vector_copy(void *source, void *destination);
extern void battle_point_transform_optional(void *source, void *destination, void *handle);
extern void battle_model_record_read_chunk_value(void *object, void *destination, int mode, s16 value);
extern void battle_object_operation_return_one(void *object, void *destination);
extern void chunk_edit_set_texture_flags_file(void *object, int value);
extern s16 battle_effect_keyframe_value(s16 count, void *transform, s16 start, s16 end);
extern void chunk_edit_first_drawable_chunk(void *handle, s16 *values, int mode);
extern void battle_object_copy_registry_position(void *source, Vec3f *destination);
extern void battle_camera_offset_rotated_by_distance(Vec3f *output, Vec3f *position, Vec3f *direction,
                        f32 unused, f32 angle, f32 scale);
extern int battle_effect_flags_to_render_mode(u32 flags);
extern void battle_effect_draw_quad(int direct, EffectPayload *payload, s16 computed,
                        f32 fade, void *value, s16 render_value, int mode);
extern void draw_context_init_default(RenderContext *context);
extern void battle_effect_render_context_init(RenderContext *context, f32 fade, u32 flags, u8 *output);
extern int draw_context_push(RenderContext *context);
extern void draw_context_pop(int value);
extern void render_texture_select_list(void *resource);
extern void battle_model_reference_draw_blended(EffectPayload *payload, s16 computed, void *resource,
                        EffectAnimation *animation, void *frame, f32 phase);
extern void battle_model_reference_draw_with_motion(EffectPayload *payload, s16 computed, void *resource,
                        EffectAnimation *animation, void *frame, f32 phase);
extern EffectTask *battle_task_node_create_counted(void (*callback)(void));
extern void battle_trail_copy_task(void);
extern void arena_allocate_filled(void *slot, s32 size, s32 flags);
extern void battle_parse_save_command_name(void *source, u32 *result);
extern void arena_free_list0_clone(void *value);
extern void battle_command_task_abort_check(void *sequence, u8 *state);

static inline void SpawnChild(EffectTask *task)
{
    EffectState *source;
    s16 duration;
    EffectOwner *owner;
    EffectTask *spawned;
    EffectPayload *payload;
    ChildState *child;
    ChildInit init;
    u32 handle;

    source = task->payload_24->state_4C;
    init.header_00 = source->header_2C;
    init.header_00.flags_10 = source->header_2C.flags_10 & ~0xF;
    init.header_00.flags_10 |= 1;
    battle_vector_copy(&source->base_50, &init.base_14);
    init.fade_20 = source->fade_10;
    init.computed_24 = source->computed_14;
    init.phase_28 = source->phase_18;
    init.render_value_2C = source->render_value_19C;
    duration = source->child_duration_19A;
    owner = source->owner_08;

    spawned = battle_task_node_create_counted(battle_trail_copy_task);
    arena_allocate_filled(&spawned->payload_24, sizeof(EffectPayload), 0);
    payload = spawned->payload_24;
    payload->common_00 = task->payload_24->common_00;
    arena_allocate_filled(&payload->state_4C, sizeof(ChildState), 0);
    child = (ChildState *)payload->state_4C;
    child->init_18 = init;
    child->owner_0C = owner;
    child->start_02 = 0;
    child->duration_04 = duration;
    battle_parse_save_command_name(payload->common_00.model_10->registry_0C, &handle);
    child->handle_14 = handle;
}

void battle_orbiting_effect_task(EffectTask *task)
{
    EffectState *state = task->payload_24->state_4C;
    EffectPayload *payload = task->payload_24;
    OwnerState *owner = state->owner_08->payload_24->state_4C;

    switch (task->state_19) {
    case 0:
        task->state_19 = 1;
        /* fall through */
    case 1:
        battle_effect_attachment_matrix_create(state->header_2C.flags_10, state->owner_08,
                    state->parameter_4C, &state->attachment_0C);
        task->state_19 = 2;
        break;

    case 2:
        if (state->frame_00 < state->start_40) {
            break;
        }
        task->state_19 = 3;
        if (state->attachment_0C == 0) {
            switch (state->header_2C.flags_10 & 0xF) {
            case 3:
                battle_character_aim_at_last_node(&state->base_50, &state->position_1C,
                            state->owner_08);
                break;
            case 0:
                battle_object_local_to_world(&state->base_50, &state->position_1C,
                            state->owner_08);
                break;
            case 1:
                battle_vector_copy(&state->base_50, &state->position_1C);
                break;
            }
        } else {
            battle_point_transform_optional(&state->base_50, &state->position_1C,
                        state->attachment_0C);
        }
        if (state->frame_00 >= state->fade_start_46) {
            if (state->fade_in_48 != 0) {
                state->fade_10 = -1.0f + 1.0f / (f32)state->fade_in_48;
            } else {
                state->fade_10 = -1.0f;
            }
        } else {
            state->fade_10 = -1.0f;
        }
        /* Degrees to 16-bit binary angle units (65536 / 360). */
        payload->common_00.angle_28[0] = (s32)(182.04445f * state->initial_angle_5C.x);
        payload->common_00.angle_28[1] = (s32)(182.04445f * state->initial_angle_5C.y);
        payload->common_00.angle_28[2] = (s32)(182.04445f * state->initial_angle_5C.z);
        battle_vector_copy(&state->initial_scale_68, &payload->common_00.scale_34);
        battle_model_record_read_chunk_value(payload->common_00.model_10->resource_08, &payload->common_00.animation_0C, 0,
                    payload->common_00.model_index_16);
        if (state->pair_18C[0] != 0 || state->pair_18C[1] != 0) {
            battle_object_operation_return_one(payload->common_00.object_00, &state->handle_28);
            chunk_edit_set_texture_flags_file(payload->common_00.object_00, 0);
        }
        /* fall through */

    case 3:
        switch (state->owner_flag_mode_19E) {
        case 1:
            owner->flags_1EC |= 0x80000000;
            break;
        case 2:
            owner->flags_1EC |= 0x40000000;
            break;
        }

        if (state->frame_00 >= state->fade_start_46 && state->fade_10 < 0.0f &&
            state->angle_04 < (f32)state->duration_44) {
            state->fade_10 += 1.0f / (f32)state->fade_in_48;
            if (state->fade_10 > 0.0f) {
                state->fade_10 = 0.0f;
            }
        }
        if (state->count_02 >= state->duration_44) {
            if (state->fade_out_4A != 0) {
                state->fade_10 -= 1.0f / (f32)state->fade_out_4A;
                if (state->fade_10 <= -1.0f) {
                    state->fade_10 = -1.0f;
                    task->state_19 = 0xFA;
                }
            } else {
                task->state_19 = 0xFA;
            }
        }

        if (state->angle_start_194 == state->angle_end_196 ||
            (state->angle_end_196 > state->frame_00 &&
             state->angle_start_194 <= state->frame_00)) {
            payload->common_00.angle_28[0] += (s32)(182.04445f * state->angle_step_17C.x);
            payload->common_00.angle_28[1] += (s32)(182.04445f * state->angle_step_17C.y);
            payload->common_00.angle_28[2] += (s32)(182.04445f * state->angle_step_17C.z);
        }

        state->computed_14 = battle_effect_keyframe_value(state->count_02, state->transform_74,
                                         state->transform_start_174,
                                         state->transform_end_176);
        if (payload->common_00.animation_0C != 0) {
            state->phase_18 += state->phase_step_190;
            if (state->phase_18 >=
                (f32)payload->common_00.animation_0C->frame_count_04 - 1.0f) {
                if ((state->header_2C.flags_10 & 0x08000000) != 0) {
                    state->phase_18 =
                        (f32)payload->common_00.animation_0C->frame_count_04 - 1.0f;
                } else {
                    state->phase_18 = 0.0f;
                }
            }
        }
        if (state->pair_18C[0] != 0 || state->pair_18C[1] != 0) {
            s16 values[2];
            values[0] = state->pair_18C[0];
            values[1] = state->pair_18C[1];
            chunk_edit_first_drawable_chunk(state->handle_28, values, 0);
        }

        {
            Vec3f direction = battle_orbit_direction;
            if (state->angle_04 >= 180.0f || state->angle_04 <= -180.0f) {
                if (state->attachment_0C == 0) {
                    switch (state->header_2C.flags_10 & 0xF) {
                    case 3:
                        battle_character_aim_at_last_node(&state->base_50, &state->position_1C,
                                    state->owner_08);
                        break;
                    case 0:
                        battle_object_local_to_world(&state->base_50, &state->position_1C,
                                    state->owner_08);
                        break;
                    case 1:
                        battle_vector_copy(&state->base_50, &state->position_1C);
                        break;
                    }
                } else {
                    battle_point_transform_optional(&state->base_50, &state->position_1C,
                                state->attachment_0C);
                }
            }
            battle_object_copy_registry_position(state->owner_08, &direction);
            battle_camera_offset_rotated_by_distance(&payload->common_00.position_1C, &state->position_1C, &direction,
                        0.0f, state->angle_04, state->scale_188);
        }

        if (state->frame_00 >= state->motion_start_42 &&
            state->frame_00 < state->duration_44 + state->start_40) {
            state->angle_04 += state->angle_step_178;
        }

        if ((state->header_2C.flags_10 & 0x04000000) != 0 ||
            payload->common_00.object_00 == 0) {
            int direct = 0;
            int mode;
            if ((state->header_2C.flags_10 & 0x20000000) != 0) {
                direct = 1;
            }
            if (state->computed_14 < 0) {
                state->computed_14 = 0;
            }
            mode = battle_effect_flags_to_render_mode(state->header_2C.flags_10);
            battle_effect_draw_quad(direct, payload, state->computed_14,
                        state->fade_10, 0, state->render_value_19C, mode);
        } else {
            RenderContext context;
            u8 saved_output;
            void *frame;

            draw_context_init_default(&context);
            saved_output = payload->common_00.output_44;
            battle_effect_render_context_init(&context, state->fade_10, state->header_2C.flags_10,
                        &payload->common_00.output_44);
            if (draw_context_push(&context) != 0) {
                render_texture_select_list(payload->common_00.resource_08);
                frame = 0;
                battle_model_record_read_chunk_value(payload->common_00.model_10->resource_08, &frame, 1,
                            payload->common_00.model_index_16);
                if (frame != 0) {
                    battle_model_reference_draw_blended(payload, state->computed_14, 0,
                                payload->common_00.animation_0C, frame, state->phase_18);
                } else {
                    battle_model_reference_draw_with_motion(payload, state->computed_14, 0,
                                payload->common_00.animation_0C, frame, state->phase_18);
                }
                draw_context_pop(0);
            }
            payload->common_00.output_44 = saved_output;
        }

        if (state->spawn_interval_198 != 0 &&
            state->frame_00 >= state->motion_start_42 &&
            state->frame_00 < state->duration_44 + state->start_40 &&
            state->count_02 % state->spawn_interval_198 == 0) {
            SpawnChild(task);
        }
        state->count_02++;
        break;

    case 0xF9:
    case 0xFA:
        owner->flags_F0 |= 0x00200000;
        switch (state->owner_flag_mode_19E) {
        case 1:
            owner->flags_1EC &= ~0x80000000;
            break;
        case 2:
            owner->flags_1EC &= ~0x40000000;
            break;
        }
        battle_effect_attachment_matrix_free(state->header_2C.flags_10, state->owner_08,
                    state->parameter_4C, &state->attachment_0C);
        arena_free_list0_clone(state);
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    }

    state->frame_00++;
    battle_command_task_abort_check(state->header_2C.sequence_00, &task->state_19);
}
