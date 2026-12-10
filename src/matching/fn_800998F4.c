#pragma fp_contract on
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define FIELD(t, p, o) (*(t *)((u8 *)(p) + (o)))
#define FLOAT_FIELD(p, o) FIELD(float, p, o)
#define INT_FIELD(p, o) FIELD(int, p, o)
#define POINTER_FIELD(p, o) FIELD(u8 *, p, o)
typedef struct {
    float x, z;
    float color[4];
} ColorSample;
typedef struct {
    u8 unknown_00[0x20];
    ColorSample samples[7];
    int lower, upper;
} BlendResource;
extern u8 *player_actor;
extern int player_ship_placed;
extern float view_near, fog_near, fog_far;
extern u32 upper_mist_colour;
extern u8 live_camera[];
extern const float lbl_80348C38, lbl_80348C3C, lbl_80348C40, lbl_80348C44, lbl_80348C48,
    lbl_80348C4C, lbl_80348C50, lbl_80348C54, lbl_80348C58, lbl_80348C5C, lbl_80348C60,
    lbl_80348C64, lbl_80348C68;
extern void clip_planes_push(void), clip_planes_pop(void), view_set_near_far(float, float),
    texture_cache_register_list(void *), actor_script_state_create(void *), route_object_draw_plain_wrapped(void *), bytes_clear(void *, u32),
    actor_script_state_free(void *), route_task_release(void *), texture_cache_release_list(void *, int);
extern int script_actor_step(void *);
extern void material_set_draw_parameters(int, int, int, int, int, int), texcoord_translate_tree(void *, int, int, int);
extern float world_wrapped_distance_falloff(int, int, float, float), math_round_toward_zero(float);
static inline void update_render_depth(u8 *task, u8 *object) {
    if (FLOAT_FIELD(object, 0x3C) > lbl_80348C3C) {
        int crossed = 0;
        if ((FLOAT_FIELD(object, 0x3C) > 0.0f &&
             FLOAT_FIELD(live_camera, 0x14) > FLOAT_FIELD(object, 0x3C) - lbl_80348C4C) ||
            (FLOAT_FIELD(object, 0x3C) < 0.0f &&
             FLOAT_FIELD(live_camera, 0x14) < lbl_80348C4C + FLOAT_FIELD(object, 0x3C)))
            crossed = 1;
        FLOAT_FIELD(task, 0x20) = crossed ? lbl_80348C40 : lbl_80348C44;
    }
}
static inline void draw_blended_object(u8 *object) {
    material_set_draw_parameters(7, 0, 0, 7, 0, 1);
    route_object_draw_plain_wrapped(object);
    material_set_draw_parameters(4, 0, 0, 7, 0, 1);
}
void fld_cloud2_layer(u8 *task) {
    u8 *object = POINTER_FIELD(task, 0x24);
    BlendResource *resource =
        (BlendResource *)(POINTER_FIELD(POINTER_FIELD(object, 0x1C8), 0x10) + 4);
    float total, x, z, weight, dx, dz;
    ColorSample accumulated;
    /* Matching-only layout: retain the retail eight-byte reservation before
       four converted channels (stack+0x10). The first two words are unused. */
    u32 color[6];
    int i, j, axis;
    u32 rgb;
    u8 *vertex;

    if (!player_actor)
        return;
    if (task[0x19] != 255 && player_ship_placed == 0)
        return;
    clip_planes_push();
    fog_near = view_near;
    fog_far = lbl_80348C38;
    view_set_near_far(view_near, lbl_80348C38);
    switch (task[0x19]) {
    /* Initialize the scrolling object and its depth ordering. */
    case 0:
        if (POINTER_FIELD(object, 0x100))
            texture_cache_register_list(POINTER_FIELD(object, 0x100));
        INT_FIELD(object, 0x2C) = 1;
        FIELD(u16, object, 0x176) = 1;
        actor_script_state_create(task);
        upper_mist_colour = 0xC4C8CD;
        FLOAT_FIELD(object, 0x38) = FLOAT_FIELD(player_actor, 0x38);
        FLOAT_FIELD(object, 0x40) = FLOAT_FIELD(player_actor, 0x40);
        FIELD(u16, object, 0x176) |= 0x2000;
        update_render_depth(task, object);
        task[0x19]++;
        break;
    /* Blend controller colors and apply player-relative texture scrolling. */
    case 1:
        total = lbl_80348C48;
        x = FLOAT_FIELD(player_actor, 0x38);
        z = FLOAT_FIELD(player_actor, 0x40);
        if (FLOAT_FIELD(live_camera, 0x14) < resource->lower &&
            FLOAT_FIELD(live_camera, 0x14) > resource->upper)
            break;
        if (script_actor_step(object))
            break;
        if (FLOAT_FIELD(object, 0x3C) > lbl_80348C3C)
            draw_blended_object(object);
        FLOAT_FIELD(object, 0x38) = x + FLOAT_FIELD(object, 0x254);
        FLOAT_FIELD(object, 0x40) = z;
        bytes_clear(&accumulated, sizeof(accumulated));

        for (i = 0; i < 7; i++) {
            weight =
                world_wrapped_distance_falloff((int)resource->samples[i].x, (int)resource->samples[i].z, x, z);
            total += weight;
            accumulated.color[0] += resource->samples[i].color[0] * weight;
            accumulated.color[1] += resource->samples[i].color[1] * weight;
            accumulated.color[2] += resource->samples[i].color[2] * weight;
            accumulated.color[3] += resource->samples[i].color[3] * weight;
        }
        /* Unsigned casts intentionally use the compiler conversion operation,
           which unrolls this loop and preserves the retail channel stores. */
        for (j = 0; j < 4; j++) {
            accumulated.color[j] /= total;
            color[j + 2] = (u32)accumulated.color[j];
        }
        rgb = (color[3] << 24) | (color[4] << 16) | (color[5] << 8);
        if (resource->lower > 100)
            upper_mist_colour = (color[3] << 16) | (color[4] << 8) | color[5];
        vertex = POINTER_FIELD(POINTER_FIELD(POINTER_FIELD(object, 0xE4), 0xC), 0) + 8;
        while (INT_FIELD(vertex, 0) != 255) {
            float ax = FLOAT_FIELD(vertex, 0), az;
            if (ax < lbl_80348C48)
                ax = -ax;
            az = FLOAT_FIELD(vertex, 8);
            if (az < lbl_80348C48)
                az = -az;
            if (ax + az > lbl_80348C50)
                FIELD(u32, vertex, 0x18) = rgb;
            else
                FIELD(u32, vertex, 0x18) = color[2] | rgb;
            vertex += 0x1C;
        }
        dx = FLOAT_FIELD(object, 0x258) + (x - FLOAT_FIELD(player_actor, 0x104));
        if (dx > lbl_80348C54)
            dx -= lbl_80348C58;
        else if (dx < lbl_80348C5C)
            dx += lbl_80348C58;
        FLOAT_FIELD(object, 0x24C) += dx;
        dz = z - FLOAT_FIELD(player_actor, 0x10C);
        if (dz > lbl_80348C60)
            dz -= lbl_80348C64;
        else if (dz < lbl_80348C68)
            dz += lbl_80348C64;
        FLOAT_FIELD(object, 0x250) -= dz;
        dx = math_round_toward_zero(FLOAT_FIELD(object, 0x24C));
        FLOAT_FIELD(object, 0x24C) -= dx;
        dz = math_round_toward_zero(FLOAT_FIELD(object, 0x250));
        FLOAT_FIELD(object, 0x250) -= dz;
        if (0.0f != dx && 0.0f != dz)
            axis = 2;
        else if (0.0f != dx)
            axis = 0;
        else if (0.0f != dz)
            axis = 1;
        else
            axis = -1;
        if (axis != -1)
            texcoord_translate_tree(POINTER_FIELD(object, 0xE4), (int)dx, (int)dz, axis);
        if (FLOAT_FIELD(object, 0x3C) <= lbl_80348C3C)
            draw_blended_object(object);
        update_render_depth(task, object);
        break;
    /* Suspended task: preserve the render-context begin/end pair. */
    case 254:
        break;
    /* Release the object and retire this task. */
    case 255:
        if (POINTER_FIELD(object, 0x100))
            texture_cache_release_list(POINTER_FIELD(object, 0x100), 0);
        actor_script_state_free(object);
        route_task_release(task);
        break;
    }
    clip_planes_pop();
}
