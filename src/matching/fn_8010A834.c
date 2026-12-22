typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct FldMoon2TaskRouteTask FldMoon2TaskRouteTask;
typedef struct FldMoon2TaskRouteObject FldMoon2TaskRouteObject;
typedef struct FldMoon2TaskRouteGroup FldMoon2TaskRouteGroup;
typedef struct FldMoon2TaskMoonOption FldMoon2TaskMoonOption;
typedef struct FldMoon2TaskRouteGlobals FldMoon2TaskRouteGlobals;
typedef struct FldMoon2TaskMoonRender FldMoon2TaskMoonRender;
typedef struct FldMoon2TaskRenderContext FldMoon2TaskRenderContext;

struct FldMoon2TaskRouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x06];
    f32 value_20;
    FldMoon2TaskRouteObject* route_24;
};

struct FldMoon2TaskRouteObject {
    u8 pad_000[0x1C8];
    FldMoon2TaskRouteGroup* group_1C8;
};

struct FldMoon2TaskRouteGroup {
    u8 pad_00[0x10];
    FldMoon2TaskMoonOption* option_10;
    u8 pad_14[0x0C];
    void* model_20;
};

struct FldMoon2TaskMoonOption {
    u32 option_00;
    f32 x_04;
    f32 z_08;
    f32 angle_0C;
    f32 distance_10;
    f32 scale_14;
    f32 alpha_18;
    u32 mode_1C;
};

struct FldMoon2TaskRouteGlobals {
    u8 pad_00[0x38];
    f32 x_38;
    u8 pad_3C[0x04];
    f32 z_40;
};

struct FldMoon2TaskMoonRender {
    void* model_00;
    u8 pad_04[0x54];
    u32* colors_58;
    u8 pad_5C[0x08];
    f32 x_64;
    f32 y_68;
    f32 z_6C;
    u8 pad_70[0x0C];
    f32 angle_7C;
    f32 angle_80;
};

struct FldMoon2TaskRenderContext {
    u8 pad_00[0x08];
    u32 flags_08;
    u8 pad_0C[0x10];
    u32 kind_1C;
    u32 mode_20;
    u8 pad_24[0x04];
};

extern FldMoon2TaskRouteGlobals* player_actor;
extern s32 player_ship_placed;
extern FldMoon2TaskMoonRender field_moon_render_state;

extern f32 lbl_80349C40;
extern f32 lbl_80349C44;
extern f32 lbl_80349C48;
extern f32 lbl_80349C4C;
extern f32 lbl_80349C50;
extern f32 lbl_80349C54;
extern f32 lbl_80349C58;
extern f32 lbl_80349C5C;
extern f32 lbl_80349C60;
extern f32 lbl_80349C64;
extern f32 lbl_80349C68;
extern f32 lbl_80349C6C;
extern f32 lbl_80349C70;
extern char fld_moon2_message[];

extern void debug_print_compiled_out(char* format, ...);
extern void texture_cache_register_list(void* model);
extern void effect_quad_init(FldMoon2TaskMoonRender* render);
extern f32 math_signed_sqrt(f32 value);
extern f32 angle_sine_16bit(s32 angle);
extern f32 angle_cosine_16bit(s32 angle);
extern u32 fn_8025A1A4(f32 value);
extern void clip_planes_push(void);
extern void view_set_near_far(f32 arg0, f32 arg1);
extern void draw_context_init_default(FldMoon2TaskRenderContext* context);
extern void draw_context_push(FldMoon2TaskRenderContext* context);
extern void render_set_depth_test(s32 arg0, s32 arg1, s32 arg2);
extern void effect_quad_draw(s32 arg0, FldMoon2TaskMoonRender* render);
extern void draw_context_pop(s32 arg0);
extern void clip_planes_pop(void);
extern void texture_cache_release_list(void* model, s32 value);
extern void route_task_release(FldMoon2TaskRouteTask* task);

/*
 * "fldMoon2" handler (lbl_802E2888): draw the shared quad field_moon_render_state as a moon
 * that rises and fades in as the player nears the option point.
 */
void fld_moon2_task(FldMoon2TaskRouteTask* task) {
    FldMoon2TaskRouteObject* route;
    FldMoon2TaskMoonRender* render;
    FldMoon2TaskMoonOption* option;
    FldMoon2TaskRenderContext context;
    f32 scaledDistance;
    f32 dx;
    f32 dz;
    f32 distance;
    s32 angle;
    u32 alpha;
    u32 color;

    route = task->route_24;
    render = &field_moon_render_state;
    option = route->group_1C8->option_10;

    if (player_actor == 0) {
        return;
    }
    if (task->state_19 != 0xFF && player_ship_placed == 0) {
        return;
    }

    switch (task->state_19) {
    case 0:
        /* Needs 7 option values: logs "fldMoon2 Option Num Error". */
        if (option->option_00 < 7) {
            debug_print_compiled_out(fld_moon2_message);
        }
        texture_cache_register_list(route->group_1C8->model_20);
        effect_quad_init(render);
        /* -20000.0f */
        task->value_20 = lbl_80349C40;
        task->state_19++;
        break;

    case 1:
        render->angle_80 = option->angle_0C;
        render->angle_7C = option->angle_0C;
        render->model_00 = route->group_1C8->model_20;

        dx = option->x_04 - player_actor->x_38;
        dz = option->z_08 - player_actor->z_40;
        /* Wrap across the world: x by 16800 beyond +-8400, z by 14400 beyond +-7200. */
        if (dx > lbl_80349C44) {
            dx -= lbl_80349C48;
        } else if (dx < lbl_80349C4C) {
            dx += lbl_80349C48;
        }
        if (dz > lbl_80349C50) {
            dz -= lbl_80349C54;
        } else if (dz < lbl_80349C58) {
            dz += lbl_80349C54;
        }

        distance = math_signed_sqrt(dx * dx + dz * dz);
        /* 1.04 * distance; nothing is drawn beyond option->distance_10. */
        scaledDistance = lbl_80349C5C * distance;
        if (scaledDistance > option->distance_10) {
            break;
        }

        /* 0..16384 (a quarter turn); height = 2000 * sin, spread = cos. */
        angle = (s32)(lbl_80349C60 * (option->distance_10 - distance) /
                      option->distance_10);
        render->y_68 = lbl_80349C64 * angle_sine_16bit(angle);
        render->x_64 = player_actor->x_38 +
                       (option->scale_14 / option->distance_10) *
                           (dx * angle_cosine_16bit(angle));
        render->z_6C = player_actor->z_40 +
                       (option->scale_14 / option->distance_10) *
                           (dz * angle_cosine_16bit(angle));

        /* 255 * alpha * closeness, clamped to 0xFF. */
        alpha = fn_8025A1A4(lbl_80349C68 * option->alpha_18 *
                            (option->distance_10 - scaledDistance) /
                            option->distance_10);
        if (alpha > 0xFF) {
            alpha = 0xFF;
        }
        color = ((u32)alpha << 24) | 0x00FFFFFF;
        render->colors_58[0] = color;
        render->colors_58[1] = color;
        render->colors_58[2] = color;
        render->colors_58[3] = color;

        /* Push the projection pair and set (-1.1, -2200). */
        clip_planes_push();
        view_set_near_far(lbl_80349C6C, lbl_80349C70);
        draw_context_init_default(&context);
        if (option->mode_1C != 0) {
            context.kind_1C = 8;
            context.mode_20 = 10;
        }
        draw_context_push(&context);
        render_set_depth_test(1, 3, 0);
        effect_quad_draw(0, render);
        render_set_depth_test(1, 3, 1);
        /* Pop the render record and the projection. */
        draw_context_pop(0);
        clip_planes_pop();
        break;

    case 0xFF:
        if (route->group_1C8->model_20 != 0) {
            texture_cache_release_list(route->group_1C8->model_20, 0);
        }
        route_task_release(task);
        break;
    }
}
