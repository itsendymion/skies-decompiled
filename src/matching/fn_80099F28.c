#pragma fp_contract on
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define FIELD(t, p, o) (*(t *)((u8 *)(p) + (o)))
#define FLOAT_FIELD(p, o) FIELD(float, p, o)
#define INT_FIELD(p, o) FIELD(int, p, o)
#define POINTER_FIELD(p, o) FIELD(u8 *, p, o)
extern float colorsky_vertical_scale, fog_near, fog_far, view_near;
extern u32 *colorsky_high_colour;
extern u32 (*colorsky_sample_colours)[3];
extern int (*colorsky_sample_points)[2];
extern float colorsky_sample_offsets[5][2];
extern u8 field_script_state[], event_flag_bits[], live_camera[];
extern void texture_cache_register_list(void *), actor_script_state_create(void *), view_set_near_far(float, float);
extern int script_actor_step(void *), actor_poll_sync_record(void *);
extern void route_object_draw_with_textures(void *), texture_cache_release_list(void *, int), actor_script_state_free(void *),
    route_task_release(void *);
extern float world_wrapped_distance_falloff(int, int, float, float), angle_cosine_16bit(int), angle_sine_16bit(int);
extern void fade_layer_set_colour(u32);
void fld_colorsky2_dome(u8 *task) {
    u8 *object = POINTER_FIELD(task, 0x24);
    float colors[5][3];
    float weights[7];
    u8 rgb[3];
    u8 *vertex;
    float first;
    float second;
    float total;
    float v;
    float ax;
    float az;
    float inverse;
    float vertical;
    float denom;
    int i;
    int j;
    int c;
    int xside;
    int zside;

    switch (task[0x19]) {
    /* Bind the controller's color tables and register the task. */
    case 0:
        texture_cache_register_list(POINTER_FIELD(object, 0x100));
        colorsky_sample_colours =
            (u32(*)[3])(POINTER_FIELD(POINTER_FIELD(object, 0x1C8), 0x10) + 0x2C);
        colorsky_high_colour = (u32 *)(POINTER_FIELD(POINTER_FIELD(object, 0x1C8), 0x10) + 0x80);
        colorsky_vertical_scale =
            0.5 / (float)FIELD(u32, POINTER_FIELD(POINTER_FIELD(object, 0x1C8), 0x10), 0x8C);
        colorsky_sample_points =
            (int(*)[2])(POINTER_FIELD(POINTER_FIELD(object, 0x1C8), 0x10) + 0x90);
        actor_script_state_create(task);
        task[0x19] = 2;
        break;
    /* Blend the sample colors, the optional ambient color and the vertex colors. */
    case 1:
        vertex = POINTER_FIELD(POINTER_FIELD(POINTER_FIELD(object, 0xE4), 0xC), 0);
        fog_near = view_near;
        fog_far = -60000.0f;
        view_set_near_far(view_near, -60000.0f);
        FIELD(u16, object, 0x176) |= 0x2000;
        INT_FIELD(object, 0x48) =
            (int)((65536.0f / 360.0f) * (float)(int)FLOAT_FIELD(field_script_state, 0x1780));
        v = FLOAT_FIELD(field_script_state, 0x1778);
        if (v < -150.0f) {
            first = 0.008 * v + 2.0;
            second = 0.0f;
        } else if (v > 150.0f) {
            second = 0.003f * (v - 150.0f);
            first = 1.0f - second;
        } else {
            first = 1.0f;
            second = 0.0f;
        }
        for (i = 0; i < 5; i++) {
            total = 0.0f;
            for (j = 0; j < 7; j++) {
                float w = world_wrapped_distance_falloff(colorsky_sample_points[j][0], colorsky_sample_points[j][1],
                                      FLOAT_FIELD(field_script_state, 0x1774) + colorsky_sample_offsets[i][0],
                                      FLOAT_FIELD(field_script_state, 0x177C) + colorsky_sample_offsets[i][1]);
                weights[j] = w;
                total += w;
            }
            for (c = 0; c < 3; c++) {
                colors[i][c] = 0.0f;
                for (j = 0; j < 7; j++)
                    colors[i][c] += weights[j] * (float)colorsky_sample_colours[j][c];
                colors[i][c] = first * colors[i][c] / total + second * (float)colorsky_high_colour[c];
            }
        }
        if (!(FIELD(u32, event_flag_bits, 0x160) & 0x8000)) {
            total = 0.0f;
            for (j = 0; j < 7; j++) {
                float w = world_wrapped_distance_falloff(
                    colorsky_sample_points[j][0], colorsky_sample_points[j][1],
                    FLOAT_FIELD(object, 0x38) -
                        1000.0f * angle_sine_16bit(INT_FIELD(live_camera, 0x20)),
                    FLOAT_FIELD(object, 0x40) -
                        1000.0f * angle_cosine_16bit(INT_FIELD(live_camera, 0x20)));
                weights[j] = w;
                total += w;
            }
            for (c = 0; c < 3; c++) {
                v = 0.0f;
                for (j = 0; j < 7; j++)
                    v += weights[j] * (float)colorsky_sample_colours[j][c];
                v = first * v / total + second * (float)colorsky_high_colour[c];
                rgb[c] = v > 255.0f ? 255 : v < 0.0f ? 0 : (u8)v;
            }
            fade_layer_set_colour(0xFF000000 | (rgb[0] << 16) | (rgb[1] << 8) | rgb[2]);
        }
        for (vertex += 8; INT_FIELD(vertex, 0) != 255; vertex += 0x1C) {
            float x = FLOAT_FIELD(vertex, 0), y = FLOAT_FIELD(vertex, 4),
                  z = FLOAT_FIELD(vertex, 8);
            xside = x > 0.0f ? 0 : 2;
            zside = z > 0.0f ? 1 : 3;
            if (x < 0.0f)
                ax = -x;
            else
                ax = x;
            if (z < 0.0f)
                az = -z;
            else
                az = z;
            denom = 0.1f + (ax + az);
            vertical = 0.5 + y * colorsky_vertical_scale;
            if (vertical > 1.0f)
                vertical = 1.0f;
            else if (vertical < 0.0f)
                vertical = 0.0f;
            inverse = 1.0f - vertical;
            for (c = 0; c < 3; c++) {
                v = colors[4][c] * vertical +
                    inverse * ((ax * colors[xside][c] + az * colors[zside][c]) / denom);
                if (v > 255.0f)
                    v = 255.0f;
                else if (v < 30.0f)
                    v = 30.0f;
                rgb[c] = (u8)v;
            }
            FIELD(u32, vertex, 0x18) =
                ((u32)rgb[0] << 24) | (rgb[1] << 16) | (rgb[2] << 8) | 255;
        }
        if (script_actor_step(object) == 0)
            route_object_draw_with_textures(object);
        if (actor_poll_sync_record(object) == 2)
            task[0x19] = 2;
        break;
    /* Suspended: keep the object updated until it resumes. */
    case 2:
        script_actor_step(object);
        if (actor_poll_sync_record(object) == 1)
            task[0x19] = 1;
        break;
    /* Release the attachment, destroy the object and retire the task. */
    case 255:
        if (POINTER_FIELD(object, 0x100)) {
            texture_cache_release_list(POINTER_FIELD(object, 0x100), 0);
            POINTER_FIELD(object, 0x100) = 0;
            actor_script_state_free(object);
            route_task_release(task);
        }
        break;
    }
}
