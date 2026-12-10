typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct Vec3i {
    s32 x, y, z;
} Vec3i;

typedef struct RenderContext {
    u32 words[9];
    u32 tint_24;
} RenderContext;

typedef struct Settings {
    s32 count_00;
    u8 pad_04[0x0C];
    s32 value_10;
    u32 flags_14;
    u32 draw_18;
    u8 pad_1C[4];
    u32 rotate_20;
    u8 pad_24[0x28];
    u32 mode_4C;
    u32 color_50;
    u32 red_54;
    u32 green_58;
    u32 blue_5C;
    u8 pad_60[4];
    u32 lit_64;
    u32 fixed_68;
    u8 pad_6C[4];
    u32 manual_70;
    f32 scale_74;
    u8 pad_78[0x10];
    u32 loop_88;
    u8 pad_8C[0x54];
    s32 spin_x_E0;
    s32 spin_y_E4;
} Settings;

typedef struct Context {
    u8 pad_00[0x10];
    Settings *settings;
} Context;

typedef struct Frames {
    u8 pad_00[4];
    u32 count_04;
} Frames;

typedef struct Resource {
    u8 pad_00[4];
    u32 handle_04;
} Resource;

typedef struct SlotList SlotList;
typedef struct Actor Actor;

typedef struct Controller {
    u8 pad_000[8];
    Actor *mirror_08;
    u8 pad_00C[0x194];
    s32 state_1A0;
} Controller;

typedef struct DrawInput {
    f32 x_00;
    f32 y_04;
    u16 index_08;
    u8 pad_0A[2];
    s32 additive_0C;
    u8 pad_10[4];
    u8 alpha_14;
    u8 pad_15[3];
    s16 spin_x_18;
    s16 spin_y_1A;
} DrawInput;

typedef struct Snapshot {
    u32 flags_00;
    u32 count_04;
    void *table_08;
    s32 timer_0C;
    u8 pad_10[4];
    u32 index_14;
    u8 pad_18[0x10];
    Vec3i target_28;
    Vec3i offset_34;
    u8 pad_40[0x24];
    s32 zero_64;
    s32 zero_68;
    s32 zero_6C;
    DrawInput input_70;
    u8 pad_8C[0x6E];
    s16 limit_FA;
} Snapshot;

struct Actor {
    u8 pad_000[0x18];
    u32 flags_18;
    f32 level_1C;
    f32 red_20;
    f32 green_24;
    f32 blue_28;
    u32 word_2C;
    u8 pad_030[8];
    Vec3f origin_38;
    Vec3i position_44;
    f32 x_50;
    f32 y_54;
    f32 z_58;
    f32 scale_x_5C;
    f32 scale_y_60;
    u8 pad_064[0x80];
    void *model_E4;
    Frames *frames_E8;
    u8 pad_0EC[0x14];
    Resource *resource_100;
    u8 pad_104[0x72];
    u16 draw_176;
    u8 pad_178[2];
    u16 id_17A;
    u8 pad_17C[0x10];
    f32 frame_18C;
    f32 speed_190;
    u8 pad_194[4];
    s32 done_198;
    s32 word_19C;
    u8 pad_1A0[0x28];
    Context *context;
    u8 pad_1CC[0xC];
    Controller *controller;
    u8 pad_1DC[0x2C];
    s16 spin_x_208;
    s16 spin_y_20A;
    Vec3i offset_20C;
    u8 pad_218[5];
    u8 play_21D;
    u8 pad_21E[0x1A];
    u16 slot_238;
    u8 pad_23A[0x12];
    Vec3i target_24C;
    u8 pad_258[4];
    void *handle_25C;
    Snapshot *snapshot_260;
    SlotList *children_264;
};

typedef struct Task Task;
struct Task {
    u8 pad_00[8];
    Task *parent;
    u8 pad_0C[0xC];
    u8 flags;
    u8 state;
    u8 unused;
    u8 priority;
    u8 pad_1C[4];
    f32 depth_20;
    Actor *actor;
};

extern s32 snapshot_special_actor_id;
extern s32 object_draw_cull_off;
extern f32 fog_near;
extern f32 fog_far;
extern f32 view_near;
extern u8 party_route[];
extern double __fabs(double);

extern s32 fade_layer_object_shown(Actor *route);
extern u32 route_chain_list_word(Actor *route, s32 index);
extern s32 actor_route_animation(s32 index, Actor *owner, f32 value);
extern void route_object_refresh_chain_word(s32 index, Actor *owner);
extern f32 byte_offset_from_255_scaled(u8 value);
extern void snapshot_child_step_motion(Actor *actor, Actor *parent, Snapshot *snapshot);
extern void render_matrix_transform_point(void *matrix, Vec3f *in, Vec3f *out);
extern void camera_angles_copy_masked(Vec3f *origin, Vec3i *position, s32 mode);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_current_rotate_euler(void *vector, s32 mode);
extern void matrix_rotation_angles_yxz(void *matrix, Vec3i *rotation);
extern void render_matrix_pop(void);
extern void matrix_rotation_angles_zyx(void *matrix, Vec3i *rotation);
extern u32 pair_table_first_word(void *table, u32 index, u32 count);
extern void draw_context_init_default(RenderContext *context);
extern void effect_blend_mode_apply(RenderContext *context, u32 color, u8 *alpha);
extern void draw_context_push(RenderContext *context);
extern void render_set_clamped_wrap(s32 mode);
extern void render_set_depth_test(s32 arg0, s32 arg1, s32 arg2);
extern void effect_quad_draw_scrolling(DrawInput *input, Vec3f *origin, Vec3i *position, s32 z, f32 *scale, u32 draw, s32 flags);
extern void draw_context_pop(s32 mode);
extern void clip_planes_push(void);
extern void view_set_near_far(f32 first, f32 second);
extern void effect_object_draw_offset(Actor *object, u32 index, u32 resource);
extern void clip_planes_pop(void);
extern void slot_list_clear_slot(SlotList *list, s32 index);
extern void arena_free_list0(void *resource);
extern void effect_task_clear_callback(Task *task);

static inline u32 StageFlags(Actor *actor)
{
    return actor->context->settings->count_00 > 4 ? actor->context->settings->flags_14 : 0;
}

static inline s32 StageValue(Actor *actor)
{
    Settings *settings = actor->context->settings;
    return settings->count_00 > 3 ? settings->value_10 : 0;
}

static inline int SpecialStage(void)
{
    int result = 0;
    if (*(int *)(party_route + 4) >= 500 && *(int *)(party_route + 4) < 600)
        result = 1;
    return result ? 1 : 0;
}

static inline void ApplyEffects(Actor *actor, f32 value)
{
    if (route_chain_list_word(actor, 0) != 0)
        actor_route_animation(0, actor, value);
    if (route_chain_list_word(actor, 1) != 0)
        route_object_refresh_chain_word(1, actor);
}

static inline void RotateByMode(Actor *actor, Settings *settings)
{
    if (settings->fixed_68 != 0) {
        camera_angles_copy_masked(&actor->origin_38, &actor->position_44, 3);
    } else if (settings->rotate_20 != 0) {
        switch (settings->rotate_20) {
        case 1:
            camera_angles_copy_masked(&actor->origin_38, &actor->position_44, 3);
            break;
        case 2:
            camera_angles_copy_masked(&actor->origin_38, &actor->position_44, 1);
            break;
        case 3:
            camera_angles_copy_masked(&actor->origin_38, &actor->position_44, 2);
            break;
        case 4:
            camera_angles_copy_masked(&actor->origin_38, &actor->position_44, 4);
            break;
        }
    }
}

static inline void BuildMatrices(Actor *actor, Actor *parent, Snapshot *snapshot, Settings *settings)
{
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    if (settings->fixed_68 == 0)
        render_matrix_current_rotate_euler(&snapshot->offset_34, 0);
    render_matrix_current_rotate_euler(&actor->position_44, 1);
    matrix_rotation_angles_yxz(0, &actor->position_44);
    render_matrix_pop();
    render_matrix_current_rotate_euler(&parent->offset_20C, 0);
    render_matrix_current_rotate_euler(&actor->position_44, 1);
    matrix_rotation_angles_zyx(0, &actor->offset_20C);
    render_matrix_pop();
}

/*
 * Child effect task spawned by snapshot_effect_task (task->parent is the spawner; its actor is the parent actor).
 * State 0 inherits the parent's resource and draw flags, then (with 6 = restart) copies the parent's
 * placement/scale, clears the snapshot and rotation, applies stage effects, derives the RGB tint and
 * picks a depth bias from stage flags before entering state 1. State 1 (running) returns to state 2 when
 * the parent is in state 1; otherwise it updates the snapshot (snapshot_child_step_motion), sets the depth, and while the
 * parent controller is idle draws either a textured quad (spinning DrawInput through effect_quad_draw_scrolling, with
 * frame advance) or the model through effect_object_draw_offset around a temporarily restored position. It then runs
 * the snapshot lifetime (loop or finish = state 3), the ping-pong frame playback state in play_21D, and
 * mirrors the frame state to the parent and the controller's mirror actor. State 2 releases the slot and
 * falls into 0xFF, which frees the snapshot and deletes the task. Other states (3 = finished) wait for
 * the parent to enter state 1.
 */
void snapshot_child_task(Task *task)
{
    RenderContext context;
    Vec3i saved;
    Vec3f view;
    u8 alpha;
    Settings *settings;
    Actor *actor;
    Actor *parent;
    Snapshot *snapshot;
    Task *owner;
    s32 saved_flag;
    u32 resource;
    DrawInput *input;

    owner = task->parent;
    actor = task->actor;
    snapshot = actor->snapshot_260;
    settings = actor->context->settings;
    if (owner->flags & 0x40)
        task->state = 0xFF;
    else {
        parent = owner->actor;
        fade_layer_object_shown(parent);
    }
    if (task->flags & 0x20)
        task->state = 0xFF;
    if (actor->id_17A == 13000)
        snapshot_special_actor_id = 13000;
    else if (actor->id_17A == 13005)
        snapshot_special_actor_id = 13005;
    else
        snapshot_special_actor_id = 0;

    switch (task->state) {
    case 0:
        task->priority = 0xFB;
        actor->resource_100 = parent->resource_100;
        actor->flags_18 |= 0x1800;
        /* fall through */
    case 6:
        actor->word_2C = parent->word_2C;
        actor->x_50 = parent->x_50;
        actor->y_54 = parent->y_54;
        actor->z_58 = parent->z_58;
        snapshot->zero_64 = snapshot->zero_68 = snapshot->zero_6C = 0;
        actor->position_44.x = actor->position_44.y = actor->position_44.z = 0;
        snapshot->target_28 = parent->target_24C;
        snapshot->offset_34 = parent->offset_20C;
        actor->spin_x_208 = actor->spin_y_20A = 0;
        ApplyEffects(actor, settings->scale_74);
        actor->red_20 = byte_offset_from_255_scaled(settings->red_54);
        actor->green_24 = byte_offset_from_255_scaled(settings->green_58);
        actor->blue_28 = byte_offset_from_255_scaled(settings->blue_5C);
        if (actor->red_20 == -1.0f && actor->green_24 == -1.0f && actor->blue_28 == -1.0f)
            actor->red_20 = actor->green_24 = actor->blue_28 = 0.0f;
        actor->draw_176 &= 0xFF00;
        if (settings->lit_64 == 0)
            actor->draw_176 |= 3;
        task->state = 1;
        if (!(StageFlags(actor) & 4)) {
            task->depth_20 = -100.0f;
            break;
        } else if (StageFlags(actor) & 8) {
            task->depth_20 = -240.0f;
            break;
        } else if (StageFlags(actor) & 0x10) {
            task->depth_20 = -16.0f;
            break;
        }
        /* fall through */
    case 1:
        if (owner->state == 1) {
            task->state = 2;
            break;
        }
        snapshot_child_step_motion(actor, parent, snapshot);
        {
            s32 stage = StageValue(actor);
            if (stage > 0) {
                task->depth_20 = -16.0f;
            } else if (stage == 0) {
                render_matrix_transform_point(0, &actor->origin_38, &view);
                task->depth_20 = view.z;
            }
        }
        if ((parent->controller ? parent->controller->state_1A0 : 1) == 0) {
            int simple = 0;
            if (actor->context->settings->mode_4C == 0 ||
                (actor->context->settings->mode_4C == 1 && actor->model_E4 == 0))
                simple = 1;
            if (simple) {
                if (actor->resource_100 != 0) {
                    alpha = 0;
                    input = &snapshot->input_70;
                    actor->spin_x_208 += (s16)settings->spin_x_E0;
                    actor->spin_y_20A += (s16)settings->spin_y_E4;
                    if (actor->spin_x_208 < -0xFF)
                        actor->spin_x_208 += 0x1FF;
                    if (actor->spin_x_208 > 0xFF)
                        actor->spin_x_208 -= 0x1FF;
                    if (actor->spin_y_20A < -0xFF)
                        actor->spin_y_20A += 0x1FF;
                    if (actor->spin_y_20A > 0xFF)
                        actor->spin_y_20A -= 0x1FF;
                    RotateByMode(actor, settings);
                    BuildMatrices(actor, parent, snapshot, settings);
                    input->x_00 = actor->x_50;
                    input->y_04 = actor->y_54;
                    if (0.0f != actor->scale_x_5C)
                        input->x_00 *= actor->scale_x_5C;
                    if (0.0f != actor->scale_y_60)
                        input->y_04 *= actor->scale_y_60;
                    input->spin_x_18 = actor->spin_x_208;
                    input->spin_y_1A = actor->spin_y_20A;
                    if (snapshot->table_08 != 0)
                        input->index_08 = pair_table_first_word(snapshot->table_08, snapshot->index_14, snapshot->count_04);
                    else
                        input->index_08 = 0;
                    input->alpha_14 = (s32)(255.0f * (1.0f + actor->level_1C));
                    draw_context_init_default(&context);
                    effect_blend_mode_apply(&context, settings->color_50, &alpha);
                    input->alpha_14 = (s32)(0.003921569f * (f32)(input->alpha_14 * alpha));
                    if (settings->color_50 == 3)
                        input->additive_0C = 1;
                    else
                        input->additive_0C = 0;
                    context.tint_24 = actor->word_2C;
                    draw_context_push(&context);
                    render_set_clamped_wrap(0);
                    if (SpecialStage() || (StageFlags(actor) & 1)) {
                        render_set_depth_test(1, 3, 0);
                        effect_quad_draw_scrolling(input, &actor->origin_38, &actor->position_44, actor->position_44.z,
                                    &actor->x_50, actor->draw_176,
                                    actor->context->settings->draw_18 & 0x80000);
                        render_set_depth_test(1, 3, 1);
                    } else if (actor->context->settings->draw_18 & 0x80000) {
                        effect_quad_draw_scrolling(input, &actor->origin_38, &actor->position_44, actor->position_44.z,
                                    &actor->x_50, actor->draw_176, 1);
                    } else {
                        effect_quad_draw_scrolling(input, &actor->origin_38, &actor->position_44, actor->position_44.z,
                                    &actor->x_50, actor->draw_176, 0);
                    }
                    if (actor->frames_E8 != 0) {
                        actor->frame_18C += actor->speed_190;
                        if (0.0f > actor->speed_190) {
                            if (0.0f > actor->frame_18C) {
                                actor->done_198 = 1;
                                actor->frame_18C = (f32)actor->frames_E8->count_04 - 1.0f;
                            }
                        } else if (actor->frame_18C > (f32)actor->frames_E8->count_04 - 1.0f) {
                            actor->done_198 = 1;
                            actor->frame_18C = 0.0f;
                        }
                    }
                    draw_context_pop(0);
                }
            } else {
                RotateByMode(actor, settings);
                saved = actor->position_44;
                BuildMatrices(actor, parent, snapshot, settings);
                saved_flag = object_draw_cull_off;
                object_draw_cull_off = 1;
                if (actor->resource_100 != 0)
                    resource = actor->resource_100->handle_04;
                else
                    resource = 0;
                if (StageFlags(actor) & 1)
                    render_set_depth_test(1, 3, 0);
                if (StageFlags(actor) & 0x40) {
                    clip_planes_push();
                    fog_near = view_near;
                    fog_far = -61000.0f;
                    view_set_near_far(fog_near, fog_far);
                }
                if (snapshot->table_08 != 0)
                    effect_object_draw_offset(actor, pair_table_first_word(snapshot->table_08, snapshot->index_14, snapshot->count_04), resource);
                else
                    effect_object_draw_offset(actor, 0, resource);
                render_set_depth_test(1, 3, 1);
                if (StageFlags(actor) & 0x40)
                    clip_planes_pop();
                object_draw_cull_off = saved_flag;
                actor->position_44 = saved;
            }
        }
        if (snapshot->limit_FA != 0 && snapshot->timer_0C > snapshot->limit_FA) {
            if (settings->loop_88 != 0) {
                snapshot->timer_0C = 0;
                snapshot->flags_00 &= 0xFFFFFF7F;
                actor->x_50 = parent->x_50;
                actor->y_54 = parent->y_54;
                actor->z_58 = parent->z_58;
            } else {
                task->state = 3;
            }
        } else {
            snapshot->timer_0C++;
        }
        if (actor->frames_E8 != 0 && settings->manual_70 == 0 && actor->play_21D != 3) {
            if (actor->play_21D == 1)
                actor->frame_18C = 0.0f;
            else if (actor->play_21D == 2)
                actor->frame_18C = (f32)actor->frames_E8->count_04 - 1.0f;
            if (0.0f < actor->speed_190) {
                if (actor->frame_18C >= (f32)actor->frames_E8->count_04 - 1.001f) {
                    actor->speed_190 = 0.0f;
                    actor->play_21D = 3;
                } else if (actor->frame_18C + actor->speed_190 > (f32)actor->frames_E8->count_04 - 1.0f) {
                    actor->play_21D = 2;
                }
            } else if (actor->frame_18C < __fabs(actor->speed_190)) {
                if (actor->frame_18C) {
                    actor->play_21D = 1;
                } else {
                    actor->speed_190 = 0.0f;
                    actor->play_21D = 3;
                }
            } else if (actor->frame_18C + actor->speed_190 < 0.0f) {
                actor->play_21D = 1;
            }
        }
        parent->frame_18C = actor->frame_18C;
        parent->speed_190 = actor->speed_190;
        parent->word_19C = actor->word_19C;
        parent->done_198 = actor->done_198;
        {
            Actor *mirror = parent->controller->mirror_08;
            if (mirror != 0) {
                mirror->frame_18C = actor->frame_18C;
                mirror->speed_190 = actor->speed_190;
                mirror->word_19C = actor->word_19C;
                mirror->done_198 = actor->done_198;
            }
        }
        break;
    case 2:
        slot_list_clear_slot(parent->children_264, actor->slot_238);
        /* fall through */
    case 0xFF:
        if (actor->snapshot_260 != 0) {
            arena_free_list0(actor->snapshot_260);
            actor->snapshot_260 = 0;
        }
        actor->children_264 = 0;
        actor->snapshot_260 = 0;
        actor->handle_25C = 0;
        effect_task_clear_callback(task);
        break;
    case 0xFE:
        break;
    case 3:
    default:
        if (owner->state == 1)
            task->state = 2;
        break;
    }
}
