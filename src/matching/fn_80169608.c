typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct FldSfilterTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} FldSfilterTaskVec3;

typedef struct FldSfilterTaskVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} FldSfilterTaskVertex;

typedef struct FldSfilterTaskBuffer {
    FldSfilterTaskVertex vertices[0x1E2];
    u32 state_2D30;
    u32 frames_2D34;
    u32 alpha_2D38;
    u32 alpha_2D3C;
    u32 target_2D40;
    u32 target_2D44;
    s32 hidden_2D48;
    s32 locked_2D4C;
} FldSfilterTaskBuffer;

typedef struct FldSfilterTaskParams {
    f32 max_00;
    f32 min_04;
    s32 wave_scale_08;
    f32 amplitude_0C;
    f32 taper_10;
    s32 phase_step_14;
    f32 width_18;
    u32 alpha_1C;
    u32 frames_20;
    u32 blend_24;
    f32 drift_28;
    f32 drift_2C;
    s32 type_30;
    s32 vertical_34;
    f32 sway_38;
    f32 upper_3C;
    f32 range_40[4];
    f32 lower_50;
} FldSfilterTaskParams;

typedef struct FldSfilterTaskConfig {
    u32 field_00;
    FldSfilterTaskParams params;
} FldSfilterTaskConfig;

typedef struct FldSfilterTaskEntry {
    u8 pad_00[0x0C];
    u32 *textures_0C;
} FldSfilterTaskEntry;

typedef struct FldSfilterTaskModel {
    u8 pad_00[0x08];
    FldSfilterTaskEntry *entry_08;
} FldSfilterTaskModel;

typedef struct FldSfilterTaskResource {
    FldSfilterTaskModel *model_00;
} FldSfilterTaskResource;

typedef struct FldSfilterTaskController {
    u8 pad_00[0x10];
    FldSfilterTaskConfig *config_10;
    u8 pad_14[0x0C];
    FldSfilterTaskResource *resource_20;
} FldSfilterTaskController;

typedef struct FldSfilterTaskRoute {
    u8 pad_00[0x1C8];
    FldSfilterTaskController *controller_1C8;
    u8 pad_1CC[0x20];
    s8 loaded_1EC;
    u8 pad_1ED[0x1F];
    s32 phase_20C;
    s32 angle_210;
    u8 pad_214[0x28];
    u32 texture_23C;
    u8 pad_240[0x0C];
    f32 scroll_u_24C;
    f32 scroll_v_250;
    u8 pad_254[0x08];
    FldSfilterTaskBuffer *buffer_25C;
} FldSfilterTaskRoute;

typedef struct FldSfilterTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x06];
    f32 depth_20;
    FldSfilterTaskRoute *route_24;
} FldSfilterTaskTask;

typedef struct FldSfilterTaskZone {
    u8 pad_00[0x24];
    u16 area_24;
    u8 pad_26[0x0E];
} FldSfilterTaskZone;

typedef struct FldSfilterTaskCamera {
    u8 pad_00[0x38];
    FldSfilterTaskVec3 position_38;
    u8 pad_44[0x04];
    s32 angle_48;
    u8 pad_4C[0x16C];
    FldSfilterTaskZone *zone_1B8;
} FldSfilterTaskCamera;

typedef struct FldSfilterTaskContext {
    u32 a;
    u32 b;
    u32 flags;
    u8 unknown[0x10];
    u32 mode;
    u32 operation;
    u32 other;
} FldSfilterTaskContext;

extern FldSfilterTaskCamera *player_actor;
extern s32 worldmap_camera_view;
extern u32 upper_mist_colour;

extern void *memcpy(void *destination, const void *source, u32 size);
extern void actor_script_state_create(FldSfilterTaskTask *task);
extern void texture_cache_register_list(void *resource);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern f32 screen_depth_map_range(f32 depth);
extern u32 panel_value_fade_by_time(s32 value, u32 target, FldSfilterTaskParams *params);
extern u32 fn_8025A1A4(f32 value);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);
extern s32 ground_floor_position(FldSfilterTaskVec3 *position, FldSfilterTaskZone *zone);
extern void render_set_clamped_wrap(s32 value);
extern void render_set_mirrored_wrap(s32 value);
extern void draw_context_init_default(FldSfilterTaskContext *context);
extern void draw_context_push(FldSfilterTaskContext *context);
extern void draw_context_pop(s32 value);
extern void render_set_depth_test(s32 a, s32 b, s32 enabled);
extern void render_texture_bind_by_key(u32 texture);
extern void primitive_textured_strip_2d(void *vertices, u32 count, u32 mode);
extern void arena_free_list0(void *resource);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void actor_script_state_free(FldSfilterTaskRoute *route);
extern void route_task_release(FldSfilterTaskTask *task);
extern s32 actor_poll_sync_record(FldSfilterTaskRoute *route);

static inline s32 fn_80169608_InHeightRange(FldSfilterTaskRoute *route)
{
    FldSfilterTaskConfig *config = route->controller_1C8->config_10;

    if (player_actor == 0) {
        return 0;
    }
    if (player_actor->position_38.y > config->params.lower_50 &&
        player_actor->position_38.y < config->params.upper_3C) {
        return 1;
    }
    return 0;
}

static inline s32 fn_80169608_InArea(FldSfilterTaskRoute *route, s32 area)
{
    FldSfilterTaskConfig *config = route->controller_1C8->config_10;
    u16 flags;
    s32 id;

    if (player_actor == 0) {
        return 0;
    }
    if (player_actor->position_38.y < config->params.min_04 ||
        player_actor->position_38.y > config->params.max_00) {
        return 0;
    }
    flags = player_actor->zone_1B8->area_24;
    id = (flags & 0x7F00) >> 8;
    if ((flags >> 8 & 0xFF) == 0) {
        return 0;
    }
    if (id == area) {
        return 1;
    }
    return 0;
}

void fld_sfilter_task(FldSfilterTaskTask *task)
{
    FldSfilterTaskRoute *route = task->route_24;
    FldSfilterTaskParams *params;
    FldSfilterTaskBuffer *buffer;
    FldSfilterTaskZone zone;
    FldSfilterTaskContext context;
    FldSfilterTaskVec3 position;
    s32 i;
    FldSfilterTaskVertex *vertex;
    s32 delta;
    u32 color;
    u32 alpha;
    u32 current;
    u32 area;
    f32 v;

    buffer = route->buffer_25C;
    params = &route->controller_1C8->config_10->params;
    if (player_actor == 0) {
        return;
    }

    switch (task->state_19) {
    case 0:
        route->loaded_1EC = 1;
        actor_script_state_create(task);
        texture_cache_register_list(route->controller_1C8->resource_20);
        route->texture_23C = route->controller_1C8->resource_20->model_00->entry_08->textures_0C[0];
        route->buffer_25C = arena_allocate_counted_list0(1, sizeof(FldSfilterTaskBuffer));
        buffer = route->buffer_25C;
        if (params->vertical_34 != 0) {
            for (i = 0, vertex = buffer->vertices; i < 0x1E2; i += 2, vertex += 2) {
                vertex[0].x = (f32)(i * 2);
                vertex[0].y = 0.0f;
                vertex[0].z = screen_depth_map_range(-0.00083333254f * (f32)params->type_30 + -2.34f);
                vertex[0].u = 0.0f;
                v = (1.0f / 241.0f) * (f32)i;
                vertex[0].v = v * params->width_18;
                vertex[0].color = 0;
                vertex[1].x = (f32)(i * 2);
                vertex[1].y = 480.0f;
                vertex[1].z = screen_depth_map_range(-0.00083333254f * (f32)params->type_30 + -2.34f);
                vertex[1].u = params->width_18;
                vertex[1].v = v * params->width_18;
                vertex[1].color = 0;
            }
        } else {
            for (i = 0, vertex = buffer->vertices; i < 0x1E2; i += 2, vertex += 2) {
                vertex[0].x = 0.0f;
                vertex[0].y = (f32)(i * 2);
                vertex[0].z = screen_depth_map_range(-0.00083333254f * (f32)params->type_30 + -2.34f);
                vertex[0].u = 0.0f;
                v = (1.0f / 241.0f) * (f32)i;
                vertex[0].v = v * params->width_18;
                vertex[0].color = 0;
                vertex[1].x = 640.0f;
                vertex[1].y = (f32)(i * 2);
                vertex[1].z = screen_depth_map_range(-0.00083333254f * (f32)params->type_30 + -2.34f);
                vertex[1].u = params->width_18;
                vertex[1].v = v * params->width_18;
                vertex[1].color = 0;
            }
        }
        route->angle_210 = player_actor->angle_48;
        buffer->hidden_2D48 = 1;
        task->depth_20 = -0.00083333254f * (f32)params->type_30 + -18.34f;
        task->state_19 = 2;
        buffer->state_2D30 = 2;
        break;

    case 1:
        switch (params->type_30) {
        case 100:
        case 101:
            color = 0xFFFFFF;
            if (params->type_30 == 100) {
                color = upper_mist_colour;
            }
            for (i = 0, vertex = buffer->vertices; i < 0x1E2; i++, vertex++) {
                alpha = panel_value_fade_by_time(i / 4, params->alpha_1C, params);
                current = vertex->color >> 24;
                vertex->color =
                    color | (fn_8025A1A4((f32)current + ((f32)alpha - (f32)current) / 3.0f) << 24);
            }
            break;
        case 102:
            /* Read through route->buffer_25C: retail reuses the entry load (r5) here. */
            if (route->buffer_25C->frames_2D34 < 1) {
                route->buffer_25C->frames_2D34 = 1;
            }
            if (buffer->hidden_2D48 != 0) {
                buffer->alpha_2D38 = fn_8025A1A4((f32)buffer->alpha_2D38 +
                                                 -(f32)buffer->alpha_2D38 / (f32)buffer->frames_2D34);
            } else {
                buffer->alpha_2D38 = fn_8025A1A4((f32)buffer->alpha_2D38 +
                                                 ((f32)params->alpha_1C - (f32)buffer->alpha_2D38) /
                                                     (f32)buffer->frames_2D34);
            }
            buffer->frames_2D34--;
            if (buffer->frames_2D34 == 0) {
                buffer->state_2D30 = ++task->state_19;
            }
            for (i = 0; i < 0x1E2; i++) {
                buffer->vertices[i].color = (buffer->alpha_2D38 << 24) | 0xFFFFFF;
            }
            break;
        default:
            if (params->vertical_34 != 0) {
                if (buffer->frames_2D34 < 1) {
                    buffer->frames_2D34 = 1;
                }
                if (buffer->hidden_2D48 != 0) {
                    buffer->alpha_2D38 = fn_8025A1A4((f32)buffer->alpha_2D38 +
                                                     -(f32)buffer->alpha_2D38 / (f32)buffer->frames_2D34);
                } else {
                    buffer->alpha_2D38 = fn_8025A1A4((f32)buffer->alpha_2D38 +
                                                     ((f32)params->alpha_1C - (f32)buffer->alpha_2D38) /
                                                         (f32)buffer->frames_2D34);
                }
                buffer->frames_2D34--;
                if (buffer->frames_2D34 == 0) {
                    buffer->state_2D30 = ++task->state_19;
                }
                for (i = 0; i < 0x1E2; i++) {
                    buffer->vertices[i].color = (buffer->alpha_2D38 << 24) | 0xFFFFFF;
                }
            } else {
                if (buffer->frames_2D34 < 1) {
                    buffer->frames_2D34 = 1;
                }
                if (buffer->hidden_2D48 != 0) {
                    buffer->alpha_2D38 = fn_8025A1A4((f32)buffer->alpha_2D38 +
                                                     -(f32)buffer->alpha_2D38 / (f32)buffer->frames_2D34);
                    buffer->alpha_2D3C = fn_8025A1A4((f32)buffer->alpha_2D3C +
                                                     -(f32)buffer->alpha_2D3C / (f32)buffer->frames_2D34);
                } else {
                    buffer->alpha_2D38 = fn_8025A1A4((f32)buffer->alpha_2D38 +
                                                     ((f32)buffer->target_2D40 - (f32)buffer->alpha_2D38) /
                                                         (f32)buffer->frames_2D34);
                    buffer->alpha_2D3C = fn_8025A1A4((f32)buffer->alpha_2D3C +
                                                     ((f32)buffer->target_2D44 - (f32)buffer->alpha_2D3C) /
                                                         (f32)buffer->frames_2D34);
                }
                buffer->frames_2D34--;
                if (buffer->frames_2D34 == 0) {
                    buffer->state_2D30 = ++task->state_19;
                }
                for (i = 0; i < 0x1E2; i++) {
                    if (i & 1) {
                        buffer->vertices[i].color = (buffer->alpha_2D3C << 24) | 0xFFFFFF;
                    } else {
                        buffer->vertices[i].color = (buffer->alpha_2D38 << 24) | 0xFFFFFF;
                    }
                }
            }
            break;
        }
        /* fall through */

    case 2:
        delta = player_actor->angle_48 - route->angle_210;
        if (delta > 0) {
            while (delta >= 0x8000) {
                delta -= 0x10000;
            }
        } else {
            while (delta < -0x8000) {
                delta += 0x10000;
            }
        }
        if (buffer->locked_2D4C == 0 &&
            ((params->type_30 != 100 && params->type_30 != 101) ||
             (worldmap_camera_view != 0 && worldmap_camera_view != 4)) &&
            (task->state_19 != 2 || buffer->hidden_2D48 == 0)) {
            switch (params->type_30) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (params->vertical_34 == 0) {
                    memcpy(&zone, player_actor->zone_1B8, sizeof(zone));
                    memcpy(&position, &player_actor->position_38, sizeof(position));
                    position.x += 80.0f * angle_cosine_16bit(player_actor->angle_48);
                    position.z -= 80.0f * angle_sine_16bit(player_actor->angle_48);
                    ground_floor_position(&position, &zone);
                    area = ((u32)zone.area_24 & 0x7F00) >> 8;
                    if ((zone.area_24 >> 8 & 0xFF) != 0 && area < 4) {
                        if (buffer->target_2D40 == 0) {
                            buffer->frames_2D34 = 10;
                            task->state_19 = 1;
                            buffer->state_2D30 = 1;
                        }
                        buffer->target_2D40 = params->alpha_1C;
                    } else {
                        if (buffer->target_2D40 != 0) {
                            buffer->frames_2D34 = 10;
                            task->state_19 = 1;
                            buffer->state_2D30 = 1;
                        }
                        buffer->target_2D40 = 0;
                    }
                    memcpy(&zone, player_actor->zone_1B8, sizeof(zone));
                    memcpy(&position, &player_actor->position_38, sizeof(position));
                    position.x -= 80.0f * angle_cosine_16bit(player_actor->angle_48);
                    position.z += 80.0f * angle_sine_16bit(player_actor->angle_48);
                    ground_floor_position(&position, &zone);
                    area = ((u32)zone.area_24 & 0x7F00) >> 8;
                    if ((zone.area_24 >> 8 & 0xFF) != 0 && area < 4) {
                        if (buffer->target_2D44 == 0) {
                            buffer->frames_2D34 = 10;
                            task->state_19 = 1;
                            buffer->state_2D30 = 1;
                        }
                        buffer->target_2D44 = params->alpha_1C;
                    } else {
                        if (buffer->target_2D44 != 0) {
                            buffer->frames_2D34 = 10;
                            task->state_19 = 1;
                            buffer->state_2D30 = 1;
                        }
                        buffer->target_2D44 = 0;
                    }
                }
                break;
            case 100:
            case 101:
            case 102:
                break;
            default:
                if (buffer->target_2D40 == 0) {
                    buffer->frames_2D34 = 10;
                    task->state_19 = 1;
                    buffer->state_2D30 = 1;
                }
                buffer->target_2D40 = params->alpha_1C;
                if (buffer->target_2D44 == 0) {
                    buffer->frames_2D34 = 10;
                    task->state_19 = 1;
                    buffer->state_2D30 = 1;
                }
                buffer->target_2D44 = params->alpha_1C;
                break;
            }

            render_set_clamped_wrap(0);
            render_set_mirrored_wrap(0);
            for (i = 0; i < 0x1E2; i += 2) {
                buffer->vertices[i].u = (1.0f - (482.0f - (f32)i) * params->taper_10 / 482.0f) *
                                  (params->amplitude_0C *
                                   angle_sine_16bit(route->phase_20C +
                                               params->wave_scale_08 * (s32)((65536.0f / 360.0f) * (f32)i))) +
                              route->scroll_u_24C;
                buffer->vertices[i + 1].u = params->width_18 + buffer->vertices[i].u;
                buffer->vertices[i + 1].v = buffer->vertices[i].v =
                    (1.0f / 241.0f) * (f32)i * params->width_18 + route->scroll_v_250;
            }
            route->phase_20C += params->phase_step_14;
            if (params->vertical_34 != 0) {
                route->scroll_u_24C += params->drift_28;
                route->scroll_v_250 += params->drift_2C - (f32)delta * params->sway_38;
            } else {
                route->scroll_u_24C += params->drift_28 - (f32)delta * params->sway_38;
                route->scroll_v_250 += params->drift_2C;
            }
            route->scroll_u_24C -= (f32)(s32)route->scroll_u_24C;
            route->scroll_v_250 -= (f32)(s32)route->scroll_v_250;

            draw_context_init_default(&context);
            if (params->blend_24 != 0) {
                context.mode = 8;
                context.operation = 10;
            }
            draw_context_push(&context);
            render_set_depth_test(0, 3, 0);
            render_texture_bind_by_key(route->texture_23C);
            primitive_textured_strip_2d(buffer, 0x1E2, 1);
            render_set_depth_test(1, 3, 1);
            draw_context_pop(0);
            route->angle_210 = player_actor->angle_48;
        }
        break;

    case 0xFF:
        if (route->loaded_1EC != 0) {
            /* Retail passes the entry load of route->buffer_25C (mr r3, r5). */
            arena_free_list0(route->buffer_25C);
            if (route->controller_1C8->resource_20 != 0) {
                texture_cache_release_list(route->controller_1C8->resource_20, 0);
            }
            actor_script_state_free(route);
        }
        route_task_release(task);
        return;
    }

    switch (params->type_30) {
    case 100:
        if (fn_80169608_InHeightRange(route)) {
            buffer->hidden_2D48 = 0;
            task->state_19 = 1;
            buffer->state_2D30 = 1;
        } else {
            task->state_19 = 2;
            buffer->state_2D30 = 2;
            buffer->hidden_2D48 = 1;
        }
        switch (actor_poll_sync_record(route)) {
        case 1:
            buffer->locked_2D4C = 0;
            break;
        case 2:
            buffer->locked_2D4C = 1;
            break;
        }
        break;
    case 101:
        if (fn_80169608_InHeightRange(route)) {
            buffer->hidden_2D48 = 0;
            task->state_19 = 1;
            buffer->state_2D30 = 1;
        } else {
            task->state_19 = 2;
            buffer->state_2D30 = 2;
            buffer->hidden_2D48 = 1;
        }
        switch (actor_poll_sync_record(route)) {
        case 1:
            buffer->locked_2D4C = 0;
            break;
        case 2:
            buffer->locked_2D4C = 1;
            break;
        }
        break;
    case 102:
        switch (actor_poll_sync_record(route)) {
        case 1:
            buffer->hidden_2D48 = 0;
            buffer->frames_2D34 = params->frames_20;
            task->state_19 = 1;
            buffer->state_2D30 = 1;
            break;
        case 2:
            buffer->hidden_2D48 = 1;
            buffer->frames_2D34 = params->frames_20;
            task->state_19 = 1;
            buffer->state_2D30 = 1;
            break;
        }
        break;
    default:
        if (fn_80169608_InArea(route, params->type_30)) {
            if (buffer->hidden_2D48 != 0) {
                buffer->hidden_2D48 = 0;
                buffer->frames_2D34 = params->frames_20;
                task->state_19 = 1;
                buffer->state_2D30 = 1;
            }
        } else if (buffer->hidden_2D48 == 0) {
            buffer->hidden_2D48 = 1;
            buffer->frames_2D34 = params->frames_20;
            task->state_19 = 1;
            buffer->state_2D30 = 1;
        }
        switch (actor_poll_sync_record(route)) {
        case 1:
            buffer->locked_2D4C = 0;
            break;
        case 2:
            buffer->locked_2D4C = 1;
            break;
        }
        break;
    }
}
