typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#pragma fp_contract on

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Rotation {
    s32 x;
    s32 y;
    s32 z;
} Rotation;

typedef struct TrailColour {
    u8 a;
    u8 r;
    u8 g;
    u8 b;
} TrailColour;

typedef struct TrailPoint {
    Vec3 position;
    u8 pad_0C[0x08];
} TrailPoint;

typedef struct TrailPacket {
    Vec3 *positions_00;
    TrailColour *colours_04;
    void *extra_08;
    s32 count_0C;
} TrailPacket;

typedef struct TrailResource {
    TrailPacket *packet_00;
    s32 count_04;
    s32 type_08;
    s32 value_0C;
} TrailResource;

typedef struct Trail {
    TrailPoint *points_00;
    s32 done_04;
    s32 count_08;
    s32 limit_0C;
    s32 frame_10;
    u8 pad_14[0x08];
    Vec3 velocity_1C;
    f32 lift_28;
    f32 spread_2C;
    TrailColour colour_30;
    f32 colour_step_34[3];
} Trail;

typedef struct Config {
    s32 kind_00;
    u8 pad_04[0x0C];
    u32 value_10;
    u8 pad_14[0x30];
    s32 follow_44;
    u8 pad_48[0x04];
    f32 length_4C;
    f32 length_range_50;
    u8 pad_54[0x04];
    s32 life_58;
    s32 life_range_5C;
    u32 red_60;
    u32 green_64;
    u32 blue_68;
    u32 spread_6C;
    f32 gravity_70;
    u8 pad_74[0x08];
    u32 mode_7C;
    u32 no_floor_80;
} Config;

typedef struct Holder {
    u8 pad_00[0x10];
    Config *config_10;
} Holder;

typedef struct Relation {
    u8 pad_000[0x1A0];
    s32 mode_1A0;
} Relation;

typedef struct Object {
    u8 pad_000[0x2C];
    u32 value_2C;
    u8 pad_030[0x198];
    Holder *holder_1C8;
    u8 pad_1CC[0x0C];
    Relation *relation_1D8;
    u8 pad_1DC[0x10];
    s8 floor_1EC;
    u8 pad_1ED[0x19];
    s16 trail_count_206;
    u8 pad_208[0x04];
    Rotation rotation_20C;
    u8 pad_218[0x04];
    u8 alpha_21C;
    u8 pad_21D[0x15];
    u16 children_232;
    u16 segments_234;
    u8 pad_236[0x02];
    u16 value_238;
    u8 pad_23A[0x12];
    Vec3 position_24C;
    f32 floor_258;
    TrailResource *resource_25C;
    Trail *trails_260;
    void *particles_264;
} Object;

typedef struct Task Task;

struct Task {
    u8 pad_00[0x08];
    Task *parent_08;
    u8 pad_0C[0x0C];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 kind_1B;
    u8 pad_1C[0x04];
    f32 depth_20;
    Object *object_24;
};

typedef struct RenderContext {
    u8 pad_00[0x1C];
    s32 x_1C;
    s32 y_20;
    u32 value_24;
} RenderContext;

extern s32 party_route[];
extern const f32 lbl_80348DE0;
extern const f32 lbl_80348DF0;
extern const f32 lbl_80348E10;
extern const f32 lbl_80348E14;
extern const f32 lbl_80348E18;
extern const f32 lbl_80348E1C;
extern const f32 lbl_80348E2C;
extern const f32 lbl_80348E30;
extern const f32 lbl_80348E34;

extern f64 __fabs(f64 value);

inline f64 fabs(f64 value)
{
    return __fabs(value);
}
extern void effect_task_clear_callback(Task *task);
extern void slot_list_clear_slot(void *particles, u16 value);
extern f32 effect_progress_curve(f32 scale, s32 numerator, s32 denominator, u32 packed);
extern s32 ground_snap_point_surface_id(Vec3 *position);
extern void draw_context_pop(s32 mode);
extern void draw_context_push(RenderContext *context);
extern void draw_context_init_default(RenderContext *context);
extern void effect_submit_line_packet(TrailPacket *packet, s32 count, s32 type, s32 flags);
extern void arena_free_list0(void *pointer);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern s32 game_rand(void);
extern void render_matrix_transform_point(void *matrix, Vec3 *input, Vec3 *output);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_copy(void *destination, void *source);
extern void render_matrix_set_identity(void *matrix);

static inline s32 battle_scene(void)
{
    s32 scene = 0;

    if (party_route[1] >= 500 && party_route[1] < 600) {
        scene = 1;
    }
    scene = scene != 0;
    return scene;
}

static inline Config *object_config(Object *object)
{
    return object->holder_1C8->config_10;
}

static inline void copy_placement(Object *object, Object *source)
{
    object->position_24C = source->position_24C;
    object->rotation_20C = source->rotation_20C;
}

static inline void release(void *pointer)
{
    if (pointer != 0) {
        arena_free_list0(pointer);
    }
}

void spark_trail_child_task(Task *task)
{
    Trail *trail;
    s32 k;
    Object *object;
    Object *source;
    Task *parent;
    Trail *trails;
    TrailResource *resource;
    TrailPoint *points;
    TrailPoint *pool;
    s32 i;
    s32 done;
    Config *config;
    s32 count;
    s32 yaw;
    s32 pitch;
    f32 matrix2[4][4];
    f32 matrix[4][4];
    RenderContext context;
    Vec3 direction;
    Vec3 offset = {0.0f, 0.0f, 0.0f};

    done = 0;
    object = task->object_24;
    parent = task->parent_08;
    config = object_config(object);
    trails = object->trails_260;
    if (parent->flags_18 & 0x40) {
        task->state_19 = 0xFF;
    } else {
        source = parent->object_24;
    }
    if (task->flags_18 & 0x20) {
        task->state_19 = 0xFF;
    }

    switch (task->state_19) {
    case 0: {
        u8 *cursor;
        f32 step;
        u32 spread;
        u8 red;
        u32 green;
        u32 blue;

        task->kind_1B = 0xFB;
        cursor = arena_allocate_counted_list0(1, sizeof(TrailResource) + sizeof(TrailPacket) + (object->segments_234 + 1) * 12 + (object->segments_234 + 1) * 8);
        resource = (TrailResource *)cursor;
        resource->packet_00 = (TrailPacket *)(cursor + 0x10);
        cursor += 0x20;
        resource->packet_00->positions_00 = (Vec3 *)cursor;
        cursor += (object->segments_234 + 1) * 12;
        resource->packet_00->colours_04 = (TrailColour *)cursor;
        cursor += (object->segments_234 + 1) * 8;
        resource->packet_00->extra_08 = cursor;
        if (config->mode_7C == 2 || config->mode_7C == 3) {
            object->alpha_21C = 0xFF;
        } else {
            object->alpha_21C = 0x80;
        }
        object->resource_25C = resource;
        spread = config->spread_6C > 100 ? 100 : config->spread_6C;
        trails->spread_2C = lbl_80348E10 * (f32)(s32)(100 - spread);
        red = config->red_60;
        step = lbl_80348DE0 / (f32)object->segments_234;
        trails->colour_30.r = red;
        green = config->green_64;
        trails->colour_30.g = green;
        blue = config->blue_68;
        trails->colour_30.b = blue;
        trails->colour_step_34[0] = red * step;
        trails->colour_step_34[1] = (u8)green * step;
        trails->colour_step_34[2] = (u8)blue * step;
        resource->type_08 = 0x62;
        task->state_19 = 6;
        task->depth_20 = (object->holder_1C8->config_10->kind_00 > 3 ? object->holder_1C8->config_10->value_10 : 0) == 0
                             ? lbl_80348E2C
                             : lbl_80348E30;
        break;
    }
    case 6: {
        f32 length;
        f32 length_range;

        copy_placement(object, source);
        render_matrix_set_identity(matrix);
        render_matrix_rotate_zyx(matrix, object->rotation_20C.x, object->rotation_20C.y, object->rotation_20C.z);
        if (!battle_scene()) {
            offset = object->position_24C;
            object->floor_1EC = ground_snap_point_surface_id(&offset);
            object->floor_258 = offset.y;
        }
        trail = trails;
        direction.x = direction.y = 0.0f;
        pool = arena_allocate_counted_list0(1, (object->segments_234 + 1) * object->trail_count_206 * sizeof(TrailPoint));
        length = config->length_4C;
        length_range = config->length_range_50;
        for (k = 0; k < object->trail_count_206; k++) {
            trail->points_00 = pool;
            pool += object->segments_234 + 1;
            trail->done_04 = 0;
            trail->count_08 = object->segments_234;
            trail->limit_0C = (s16)config->life_58 +
                              (s16)(s32)((f32)(s16)config->life_range_5C * (lbl_80348E14 * (f32)game_rand()));
            if (trail->limit_0C < 0) {
                trail->limit_0C = 0;
            }
            trail->frame_10 = 0;
            yaw = lbl_80348E18 * (trails->spread_2C * (lbl_80348E14 * (f32)game_rand()));
            pitch = lbl_80348E18 * (lbl_80348E1C * (lbl_80348E14 * (f32)game_rand()));
            direction.z = length + length_range * (lbl_80348E14 * (f32)game_rand());
            render_matrix_copy(matrix2, matrix);
            render_matrix_rotate_zyx(matrix2, yaw, 0, pitch);
            render_matrix_transform_point(matrix2, &direction, &trail->velocity_1C);
            trail->lift_28 = 0.0f;
            trail++;
        }
        source->children_232++;
        task->state_19 = 1;
    }
    case 1:
        draw_context_init_default(&context);
        context.value_24 = object->value_2C;
        switch (config->mode_7C) {
        case 0:
            context.x_1C = 10;
            context.y_20 = 10;
            break;
        case 1:
            context.x_1C = 8;
            context.y_20 = 6;
            break;
        case 2:
            context.x_1C = 8;
            context.y_20 = 6;
            break;
        case 3:
            context.x_1C = 11;
            context.y_20 = 7;
            break;
        default:
            context.x_1C = 10;
            context.y_20 = 10;
            break;
        }
        draw_context_push(&context);
        resource = object->resource_25C;
        if (config->follow_44 <= -1) {
            copy_placement(object, source);
        }
        trail = trails;
        for (i = 0; i < object->trail_count_206; i++) {
            s32 j;

            count = 0;
            points = trail->points_00;
            if (trail->done_04 == 0) {
                if (trail->frame_10 >= trail->limit_0C) {
                    trail->count_08--;
                    if (trail->count_08 <= 1) {
                        trail->done_04 = 1;
                    } else {
                        for (j = 0; j < trail->count_08;) {
                            count++;
                            if (!points[j].position.x && !points[j].position.y && !points[j].position.z) {
                                j = trail->count_08;
                            } else {
                                j++;
                            }
                        }
                        if (count > 1) {
                            TrailPoint *point = points;
                            Vec3 *position = resource->packet_00->positions_00;
                            TrailColour *colour = resource->packet_00->colours_04;

                            for (j = 0; j < count; j++) {
                                position->x = point->position.x + object->position_24C.x;
                                position->y = point->position.y + object->position_24C.y;
                                position->z = point->position.z + object->position_24C.z;
                                if (j == count - 1) {
                                    if (config->mode_7C == 2 || config->mode_7C == 1) {
                                        colour->r = trails->colour_step_34[0] * (f32)trail->count_08;
                                        colour->g = trails->colour_step_34[1] * (f32)trail->count_08;
                                        colour->b = trails->colour_step_34[2] * (f32)trail->count_08;
                                    } else {
                                        *(u32 *)colour = 0;
                                    }
                                    colour->a = 0;
                                } else {
                                    colour->a = object->alpha_21C;
                                    colour->r = trails->colour_step_34[0] * (f32)trail->count_08;
                                    colour->g = trails->colour_step_34[1] * (f32)trail->count_08;
                                    colour->b = trails->colour_step_34[2] * (f32)trail->count_08;
                                }
                                position++;
                                colour++;
                                point++;
                            }
                        }
                    }
                } else {
                    f32 decay;

                    trail->frame_10++;
                    for (j = trail->count_08 - 1; j >= 1; j--) {
                        s32 prev = j - 1;

                        points[j].position = points[prev].position;
                    }
                    decay = effect_progress_curve(0.0f, trail->frame_10, trail->limit_0C, 0x30101);
                    offset.x = trail->velocity_1C.x * decay;
                    offset.y = trail->velocity_1C.y * decay;
                    offset.z = trail->velocity_1C.z * decay;
                    offset.y += trail->lift_28 * decay;
                    if (!battle_scene() && object->floor_1EC != -1) {
                        if (object->position_24C.y + (offset.y + points->position.y) < object->floor_258 &&
                            config->no_floor_80 == 0) {
                            f32 scale = points->position.y + object->position_24C.y - object->floor_258;

                            scale /= fabs(offset.y);

                            offset.x *= scale;
                            offset.y *= scale;
                            offset.z *= scale;
                            trail->velocity_1C.y *= lbl_80348E34;
                            trail->lift_28 *= lbl_80348E34;
                        }
                    }
                    trail->lift_28 -= config->gravity_70;
                    points->position.x += offset.x;
                    points->position.y += offset.y;
                    points->position.z += offset.z;
                    {
                        s32 n = trail->count_08;
                        TrailPoint *point = points;

                        for (j = 0; j < n; point++) {
                            count++;
                            if (point->position.x || point->position.y || point->position.z) {
                                j++;
                            } else {
                                j = n;
                            }
                        }
                    }
                    if (count > 1) {
                        TrailPoint *point = points;
                        Vec3 *position = resource->packet_00->positions_00;
                        TrailColour *colour = resource->packet_00->colours_04;

                        for (j = 0; j < count; j++) {
                            position->x = point->position.x + object->position_24C.x;
                            position->y = point->position.y + object->position_24C.y;
                            position->z = point->position.z + object->position_24C.z;
                            if (j == count - 1) {
                                if (config->mode_7C == 2 || config->mode_7C == 1) {
                                    *colour = trails->colour_30;
                                } else {
                                    *(u32 *)colour = 0;
                                }
                                colour->a = 0;
                            } else {
                                colour->a = object->alpha_21C;
                                colour->r = trails->colour_30.r;
                                colour->g = trails->colour_30.g;
                                colour->b = trails->colour_30.b;
                            }
                            position++;
                            colour++;
                            point++;
                        }
                    }
                }
                resource->packet_00->count_0C = count;
                resource->count_04 = count;
                resource->value_0C = 0;
                if (count > 1 && (source->relation_1D8 != 0 ? source->relation_1D8->mode_1A0 : 1) == 0) {
                    effect_submit_line_packet(resource->packet_00, resource->count_04, resource->type_08, 0x85000);
                }
            } else {
                done++;
            }
            if (done >= object->trail_count_206) {
                source->children_232--;
                if (source->children_232 == 0xFFFF) {
                    source->children_232 = 0;
                }
                if (trails->points_00 != 0) {
                    arena_free_list0(trails->points_00);
                    trails->points_00 = 0;
                }
                task->state_19 = 3;
            }
            trail++;
        }
        draw_context_pop(0);
        break;
    case 2:
        slot_list_clear_slot(source->particles_264, object->value_238);
    case 0xFF:
        release(object->resource_25C);
        if (trails != 0) {
            if (trails->points_00 != 0) {
                arena_free_list0(trails->points_00);
                trails->points_00 = 0;
            }
            release(trails);
        }
        object->particles_264 = 0;
        object->trails_260 = 0;
        object->resource_25C = 0;
        effect_task_clear_callback(task);
        break;
    case 0xFE:
        break;
    case 3:
    default:
        if (parent->state_19 == 1) {
            task->state_19 = 2;
        }
        break;
    }
}
