typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#pragma fp_contract on

typedef struct TrailParticleChildTaskVec {
    f32 x;
    f32 y;
    f32 z;
} TrailParticleChildTaskVec;

typedef struct TrailParticleChildTaskRotation {
    s32 x;
    s32 y;
    s32 z;
} TrailParticleChildTaskRotation;

typedef struct TrailParticleChildTaskConfig {
    s32 count_00;
    u8 pad_04[0x0C];
    u32 value_10;
    u8 pad_14[0x30];
    s32 follow_44;
    u32 render_48;
    u32 texture_4c;
    u32 blend_50;
    u8 pad_54[0x04];
    f32 value_58;
    u8 pad_5c[0x04];
    u32 loop_60;
    u8 pad_64[0x04];
    f32 length_68;
    f32 length_range_6c;
    u32 check_70;
    u8 pad_74[0x04];
    s32 fade_78;
    s32 life_7c;
    s32 life_range_80;
    u32 spread_84;
    f32 gravity_88;
    u32 no_floor_8c;
    u32 scale_90;
    TrailParticleChildTaskVec scale_94;
    f32 spin_a0;
    u32 random_rotation_a4;
    s32 rotation_a8[3];
    s32 rotation_step_b4[3];
    u8 pad_c0[0x208];
    u32 color_2c8[3];
} TrailParticleChildTaskConfig;

typedef struct TrailParticleChildTaskHolder {
    u8 pad_00[0x10];
    TrailParticleChildTaskConfig *config_10;
} TrailParticleChildTaskHolder;

typedef struct TrailParticleChildTaskRelation {
    u8 pad_000[0x1A0];
    s32 mode_1a0;
} TrailParticleChildTaskRelation;

typedef struct TrailParticleChildTaskParticle {
    TrailParticleChildTaskVec position;
    TrailParticleChildTaskRotation rotation;
    TrailParticleChildTaskVec scale;
    s32 delay_24;
    s32 frame_28;
    u8 alpha_2c;
    u8 pad_2d[0x03];
    f32 value_30;
} TrailParticleChildTaskParticle;

typedef struct TrailParticleChildTaskStrand {
    u8 pad_00[0x04];
    s32 done_04;
    s32 count_08;
    s32 life_0c;
    s32 fade_10;
    s32 age_14;
    f32 floor_18;
    f32 radius_1c;
    TrailParticleChildTaskVec velocity_20;
    u8 pad_2c[0x0C];
    f32 lift_38;
    u8 pad_3c[0x0C];
    u8 alpha_48;
    u8 pad_49[0x03];
} TrailParticleChildTaskStrand;

typedef struct TrailParticleChildTaskObject {
    u8 pad_000[0x18];
    u32 flags_18;
    f32 fade_1c;
    f32 color_20[3];
    u32 value_2c;
    u8 pad_030[0x20];
    TrailParticleChildTaskVec scale_50;
    u8 pad_05c[0x88];
    u32 handle_e4;
    u8 pad_0e8[0x18];
    u32 value_100;
    u8 pad_104[0x72];
    u16 draw_176;
    u8 pad_178[0x14];
    f32 value_18c;
    u8 pad_190[0x38];
    TrailParticleChildTaskHolder *holder_1c8;
    u8 pad_1cc[0x0C];
    TrailParticleChildTaskRelation *relation_1d8;
    u8 pad_1dc[0x10];
    s8 floor_1ec;
    u8 pad_1ed[0x19];
    s16 strand_count_206;
    u8 pad_208[0x04];
    TrailParticleChildTaskRotation rotation_20c;
    s32 anim_frames_218;
    u8 alpha_21c;
    u8 pad_21d;
    u8 color_21e[3];
    u8 colored_221;
    u8 plain_222;
    u8 pad_223[0x0F];
    u16 children_232;
    u16 segments_234;
    u8 pad_236[0x02];
    u16 value_238;
    u8 pad_23a[0x12];
    TrailParticleChildTaskVec position_24c;
    f32 radius_258;
    void *context_25c;
    TrailParticleChildTaskStrand *strands_260;
    TrailParticleChildTaskParticle *particles_264;
    TrailParticleChildTaskParticle *draw_268;
} TrailParticleChildTaskObject;

typedef struct TrailParticleChildTaskTask TrailParticleChildTaskTask;

struct TrailParticleChildTaskTask {
    u8 pad_00[0x08];
    TrailParticleChildTaskTask *parent_08;
    u8 pad_0c[0x0C];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a;
    u8 kind_1b;
    u8 pad_1c[0x04];
    f32 depth_20;
    TrailParticleChildTaskObject *object_24;
};

typedef struct TrailParticleChildTaskContext {
    u8 pad_00[0x24];
    u32 value_24;
} TrailParticleChildTaskContext;

extern s32 party_route[];
extern const f32 lbl_80348DE0;
extern const f32 lbl_80348DE4;
extern const f32 lbl_80348E10;
extern const f32 lbl_80348E14;
extern const f32 lbl_80348E18;
extern const f32 lbl_80348E1C;
extern const f64 lbl_80348E20;
extern const f32 lbl_80348E28;
extern const f32 lbl_80348E2C;
extern const f32 lbl_80348E30;
extern const f32 lbl_80348E34;

extern s32 effect_param_pairs_count(TrailParticleChildTaskObject *object, s32 index);
extern void *effect_parameter_address(TrailParticleChildTaskObject *object, s32 index);
extern s32 pair_table_second_word(void *frames, s32 frame, s32 count);
extern f32 effect_progress_curve(f32 scale, s32 numerator, s32 denominator, u32 packed);
extern void effect_particle_draw(TrailParticleChildTaskObject *object, TrailParticleChildTaskObject *source, TrailParticleChildTaskParticle *particle);
extern void *route_chain_list_word(TrailParticleChildTaskObject *object, s32 index);
extern f32 model_extent_scaled(s32 kind, void *model, TrailParticleChildTaskVec *scale);
extern f32 byte_offset_from_255_scaled(u8 value);
extern void effect_task_clear_callback(TrailParticleChildTaskTask *task);
extern void slot_list_clear_slot(void *particles, u16 value);
extern void effect_blend_mode_apply(TrailParticleChildTaskContext *context, u32 texture, void *out);
extern s8 ground_snap_point_surface_id(TrailParticleChildTaskVec *position);
extern void route_object_refresh_chain_word(s32 mode, TrailParticleChildTaskObject *object);
extern void actor_route_animation(f32 value, s32 mode, TrailParticleChildTaskObject *object);
extern void *model_chunk_skip_known_header(u32 handle);
extern void draw_context_pop(s32 mode);
extern void draw_context_push(TrailParticleChildTaskContext *context);
extern void draw_context_init_default(TrailParticleChildTaskContext *context);
extern void arena_free_list0(void *pointer);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern s32 game_rand(void);
extern f64 fn_802629F0(f64 x, f64 y);
extern f32 math_signed_sqrt(f32 value);
extern f64 __fabs(f64 value);

inline f64 fabs(f64 value)
{
    return __fabs(value);
}
extern void render_matrix_transform_point(void *matrix, TrailParticleChildTaskVec *input, TrailParticleChildTaskVec *output);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_set_identity(void *matrix);

static inline s32 fn_800A4924_plain(TrailParticleChildTaskObject *object)
{
    s32 plain = 0;

    if (object->holder_1c8->config_10->render_48 == 0 ||
        (object->holder_1c8->config_10->render_48 != 0 && object->handle_e4 == 0)) {
        plain = 1;
    }
    return plain;
}

static inline void fn_800A4924_release(void *pointer)
{
    if (pointer != 0) {
        arena_free_list0(pointer);
    }
}

static inline s32 fn_800A4924_battle_scene(void)
{
    s32 scene = 0;

    if (party_route[1] >= 500 && party_route[1] < 600) {
        scene = 1;
    }
    scene = scene != 0;
    return scene;
}

static inline void fn_800A4924_copy_placement(TrailParticleChildTaskObject *object, TrailParticleChildTaskObject *source)
{
    object->position_24c = source->position_24c;
    object->rotation_20c = source->rotation_20c;
}

static inline void fn_800A4924_emit(TrailParticleChildTaskObject *object, TrailParticleChildTaskParticle *particles,
                                    TrailParticleChildTaskParticle *draw, s32 count)
{
    f32 alpha_step;
    s32 i;

    alpha_step = object->alpha_21c / count;
    for (i = 0; i < count; i++) {
        draw->position.x = particles->position.x + object->position_24c.x;
        draw->position.y = particles->position.y + object->position_24c.y;
        draw->position.z = particles->position.z + object->position_24c.z;
        draw->alpha_2c = alpha_step * (f32)(count - i);
        particles++;
        draw++;
    }
}

void trail_particle_child_task(TrailParticleChildTaskTask *task)
{
    TrailParticleChildTaskConfig *config;
    TrailParticleChildTaskParticle *draw;
    TrailParticleChildTaskParticle *particles;
    TrailParticleChildTaskStrand *strand;
    s32 i;
    TrailParticleChildTaskParticle *target;
    TrailParticleChildTaskParticle *particle;
    s32 j;
    TrailParticleChildTaskParticle *first;
    s32 count;
    s32 base;
    TrailParticleChildTaskStrand *strands;
    TrailParticleChildTaskTask *parent;
    TrailParticleChildTaskObject *object;
    TrailParticleChildTaskObject *source;
    s32 done;
    s32 anim_frames;
    void *frames;

    TrailParticleChildTaskVec direction = {0.0f, 0.0f, 1.0f};
    TrailParticleChildTaskVec offset = {0.0f, 0.0f, 0.0f};
    f32 matrix[4][4];
    TrailParticleChildTaskContext context;
    u8 out[4];
    done = 0;
    object = task->object_24;
    parent = task->parent_08;
    config = object->holder_1c8->config_10;
    strands = object->strands_260;
    if (parent->flags_18 & 0x40) {
        task->state_19 = 0xFF;
    } else {
        source = parent->object_24;
        anim_frames = effect_param_pairs_count(source, 0x31);
        object->anim_frames_218 = anim_frames;
        frames = effect_parameter_address(source, 0x31);
        object->plain_222 = fn_800A4924_plain(source);
    }
    if (task->flags_18 & 0x20) {
        task->state_19 = 0xFF;
    }
    switch (task->state_19) {
    case 0xfe:
    default:
        break;
    case 0: {
        TrailParticleChildTaskParticle *buffer;
        s32 n;
        s32 segment;
        f32 floor;
        f32 spread;
        f32 spin;

        task->kind_1b = 0xFB;
        if (!config->length_68) {
            task->state_19 = 2;
            break;
        }
        if (config->check_70 != 0 && (u32)source->holder_1c8->config_10->count_00 >= 0xB1) {
            object->colored_221 = 1;
        } else {
            object->colored_221 = 0;
        }
        object->value_100 = source->value_100;
        spin = config->value_58;
        if (route_chain_list_word(object, 0) != 0) {
            actor_route_animation(spin, 0, object);
        }
        if (route_chain_list_word(object, 1) != 0) {
            route_object_refresh_chain_word(1, object);
        }
        object->flags_18 |= 0x1000;
        if (config->blend_50 == 1) {
            object->draw_176 = 0;
        } else {
            object->draw_176 = 3;
        }
        fn_800A4924_copy_placement(object, source);
        buffer = arena_allocate_counted_list0(1, object->segments_234 * 0x34);
        particle = arena_allocate_counted_list0(1, object->strand_count_206 * object->segments_234 * 0x34);
        object->draw_268 = buffer;
        object->particles_264 = particle;
        object->alpha_21c = 0xFF;
        if (!fn_800A4924_battle_scene()) {
            offset = object->position_24c;
            object->floor_1ec = ground_snap_point_surface_id(&offset);
            floor = offset.y;
        }
        spread = lbl_80348E10 * (f32)(100 - (config->spread_84 > 100 ? 100 : config->spread_84));
        for (n = 0; n < object->strand_count_206; n++) {
            s32 yaw;
            s32 pitch;

            strands->done_04 = 0;
            strands->count_08 = object->segments_234;
            strands->life_0c = (s16)config->life_7c +
                              (s16)(s32)((f32)(s16)config->life_range_80 *
                                         (lbl_80348E14 * (f32)game_rand()));
            strands->fade_10 = (s16)config->fade_78;
            if (strands->life_0c < 0) {
                strands->life_0c = 0;
            }
            if (strands->fade_10 > strands->life_0c) {
                strands->fade_10 = strands->life_0c - 1;
            }
            if (strands->fade_10 < 0) {
                strands->fade_10 = 0;
            }
            strands->age_14 = 0;
            strands->alpha_48 = 0xFF;
            yaw = lbl_80348E18 * (spread * (lbl_80348E14 * (f32)game_rand()));
            pitch = lbl_80348E18 * (lbl_80348E1C * (lbl_80348E14 * (f32)game_rand()));
            direction.y = 0.0f;
            direction.x = 0.0f;
            direction.z = config->length_68 + config->length_range_6c * (lbl_80348E14 * (f32)game_rand());
            render_matrix_set_identity(matrix);
            render_matrix_rotate_zyx(matrix, object->rotation_20c.x, object->rotation_20c.y, object->rotation_20c.z);
            render_matrix_rotate_zyx(matrix, yaw, 0, pitch);
            render_matrix_transform_point(matrix, &direction, &strands->velocity_20);
            if (config->scale_90 != 0) {
                strands->velocity_20.x *= config->scale_94.x;
                strands->velocity_20.y *= config->scale_94.y;
                strands->velocity_20.z *= config->scale_94.z;
            }
            strands->lift_38 = 0.0f;
            for (segment = 0; segment < object->segments_234; segment++) {
                f32 size;

                if (config->spin_a0 <= 0.0f) {
                    size = 0.0f;
                } else {
                    size = config->spin_a0 - lbl_80348DE0;
                }
                size *= lbl_80348E14 * (f32)game_rand();
                if (segment == 0) {
                    particle->rotation.x = config->rotation_a8[0];
                    particle->rotation.y = config->rotation_a8[1];
                    particle->rotation.z = config->rotation_a8[2];
                    if (config->random_rotation_a4 != 0) {
                        particle->rotation.x = lbl_80348E18 * (lbl_80348E1C * (lbl_80348E14 * (f32)game_rand()));
                        particle->rotation.y = lbl_80348E18 * (lbl_80348E1C * (lbl_80348E14 * (f32)game_rand()));
                        particle->rotation.z = lbl_80348E18 * (lbl_80348E1C * (lbl_80348E14 * (f32)game_rand()));
                    }
                    particle->value_30 = object->value_18c;
                    particle->scale.x = source->scale_50.x * (lbl_80348DE0 + size);
                    particle->scale.y = source->scale_50.y * (lbl_80348DE0 + size);
                    particle->scale.z = source->scale_50.z * (lbl_80348DE0 + size);
                    if (particle->scale.x < 0.0f) {
                        particle->scale.x = 0.0f;
                    }
                    if (particle->scale.y < 0.0f) {
                        particle->scale.y = 0.0f;
                    }
                    if (particle->scale.z < 0.0f) {
                        particle->scale.z = 0.0f;
                    }
                    particle->delay_24 = pair_table_second_word(frames, 0, anim_frames) + 1;
                    particle->frame_28 = 0;
                }
                if (fn_800A4924_plain(object)) {
                    strands->radius_1c = math_signed_sqrt((f32)fn_802629F0(particle->scale.x, lbl_80348E20) + (f32)fn_802629F0(particle->scale.y, lbl_80348E20));
                    strands->floor_18 = lbl_80348E28 * strands->radius_1c + floor;
                } else {
                    strands->radius_1c = model_extent_scaled(7, model_chunk_skip_known_header(object->handle_e4), &particle->scale);
                    strands->floor_18 = floor + strands->radius_1c;
                }
                particle++;
            }
            strands++;
        }
        if (object->colored_221) {
            object->color_21e[0] = config->color_2c8[0];
            object->color_21e[1] = config->color_2c8[1];
            object->color_21e[2] = config->color_2c8[2];
            if (object->color_21e[0] == 0 && object->color_21e[1] == 0 && object->color_21e[2] == 0) {
                object->color_21e[0] = object->color_21e[1] = object->color_21e[2] = 0xFF;
            }
            object->color_20[0] = byte_offset_from_255_scaled(object->color_21e[0]);
            object->color_20[1] = byte_offset_from_255_scaled(object->color_21e[1]);
            object->color_20[2] = byte_offset_from_255_scaled(object->color_21e[2]);
        }
        source->children_232++;
        task->state_19 = 1;
        task->depth_20 = (object->holder_1c8->config_10->count_00 > 3 ? object->holder_1c8->config_10->value_10 : 0) == 0
                             ? lbl_80348E2C
                             : lbl_80348E30;
        break;
    }
    case 1: {
        draw = object->draw_268;
        particles = object->particles_264;
        strand = object->strands_260;
        if (config->follow_44 <= -1) {
            fn_800A4924_copy_placement(object, source);
        }
        if (fn_800A4924_plain(object)) {
            draw_context_init_default(&context);
            context.value_24 = object->value_2c;
            effect_blend_mode_apply(&context, config->texture_4c, out);
            object->context_25c = &context;
            draw_context_push(&context);
        }
        for (i = 0; i < object->strand_count_206; i++) {
            count = 0;
            base = i * object->segments_234;
            first = &particles[base];

            if (strand->done_04 == 0) {
                if (strand->age_14 >= strand->life_0c) {
                    strand->count_08--;
                    if (strand->count_08 <= 0) {
                        strand->done_04 = 1;
                    } else {
                        TrailParticleChildTaskParticle *p = first;

                        strand->age_14++;
                        for (j = 0; j < strand->count_08; p++) {
                            count++;
                            if (!p->position.x && !p->position.y &&
                                !p->position.z) {
                                j = strand->count_08;
                            } else {
                                j++;
                            }
                        }
                        fn_800A4924_emit(object, first, draw, count);
                    }
                } else {
                    f32 decay;
                    f32 next_y;
                    f32 base_y;
                    f32 origin_y;

                    strand->age_14++;
                    for (j = strand->count_08 - 1; j >= 1; j--) {
                        particles[base + j] = particles[base + j - 1];
                    }
                    j = strand->life_0c + object->segments_234 - 1;
                    decay = effect_progress_curve(0.0f, strand->age_14, j, 0x20101);
                    offset.x = strand->velocity_20.x * decay;
                    offset.y = strand->velocity_20.y * decay;
                    offset.z = strand->velocity_20.z * decay;
                    offset.y += strand->lift_38 * decay;
                    base_y = first->position.y;
                    origin_y = object->position_24c.y;
                    next_y = origin_y + (offset.y + base_y);
                    if (!fn_800A4924_battle_scene() && object->floor_1ec != -1 && next_y < strand->floor_18 &&
                        config->no_floor_8c == 0) {
                        f32 scale = origin_y + base_y - strand->floor_18;

                        scale /= fabs(offset.y);

                        offset.x *= scale;
                        offset.y *= scale;
                        offset.z *= scale;
                        strand->velocity_20.y *= lbl_80348E34;
                        strand->lift_38 *= lbl_80348E34;
                    }
                    strand->lift_38 -= config->gravity_88;
                    first->position.x += offset.x;
                    first->position.y += offset.y;
                    first->position.z += offset.z;
                    first->rotation.x += config->rotation_step_b4[0];
                    first->rotation.y += config->rotation_step_b4[1];
                    first->rotation.z += config->rotation_step_b4[2];
                    for (j = 0; j < strand->count_08;) {
                        count++;
                        if (!particles[base + j].position.x && !particles[base + j].position.y &&
                            !particles[base + j].position.z) {
                            j = strand->count_08;
                        } else {
                            j++;
                        }
                    }
                    fn_800A4924_emit(object, first, draw, count);
                }
                if (strand->done_04 == 0) {
                    if (anim_frames != 0) {
                        if (first->delay_24 == 0 && first->frame_28 < anim_frames) {
                            first->frame_28++;
                            if (first->frame_28 == anim_frames && config->loop_60 != 0) {
                                first->frame_28 = 0;
                            }
                            if (first->frame_28 < anim_frames) {
                                first->delay_24 = pair_table_second_word(frames, first->frame_28, anim_frames) - 1;
                            }
                        } else if (first->frame_28 != anim_frames) {
                            first->delay_24--;
                        }
                        if (first->frame_28 == anim_frames && first->frame_28 > 0) {
                            first->frame_28 = anim_frames - 1;
                        }
                    } else {
                        first->frame_28 = 0;
                    }
                    target = draw;
                    for (j = 0; j < count; j++) {
                        target->frame_28 = first->frame_28;
                        target->value_30 = first->value_30;
                        target->rotation = first->rotation;
                        target->scale = first->scale;
                        if ((source->relation_1d8 != 0 ? source->relation_1d8->mode_1a0 : 1) == 0) {
                            object->radius_258 = strand->radius_1c;
                            object->fade_1c = byte_offset_from_255_scaled(strand->alpha_48);
                            effect_particle_draw(object, source, target);
                        }
                        first++;
                        target++;
                    }
                }
                j = strand->life_0c + object->segments_234 - 1;
                if (strand->age_14 + strand->fade_10 >= j) {
                    strand->alpha_48 = (lbl_80348DE4 / (f32)(strand->fade_10 + 1)) * (f32)(j - strand->age_14);
                }
            } else {
                done++;
            }
            if (done >= object->strand_count_206) {
                task->state_19 = 2;
            }
            strand++;
        }
        if (fn_800A4924_plain(object)) {
            draw_context_pop(0);
        }
        break;
    }
    case 2:
        source->children_232--;
        if (source->children_232 == 0xFFFF) {
            source->children_232 = 0;
        }
        slot_list_clear_slot(source->particles_264, object->value_238);
    case 0xFF:
        particles = object->particles_264;
        strands = object->strands_260;

        if (object->draw_268 != 0) {
            fn_800A4924_release(object->draw_268);
        }
        if (strands != 0) {
            fn_800A4924_release(strands);
            fn_800A4924_release(particles);
        }
        object->draw_268 = 0;
        object->particles_264 = 0;
        object->strands_260 = 0;
        object->context_25c = 0;
        effect_task_clear_callback(task);
        break;
    }
}
