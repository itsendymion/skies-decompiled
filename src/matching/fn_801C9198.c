typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

/* Ending credits sequence (sound m04s, "/ending/*.mll" art). */

typedef struct EndingRect {
    u32 value;
    f32 coords[8];
} EndingRect;

typedef struct EndingPanel {
    u16 tex;
    u16 quad[4];
    u16 tex2;
    u16 quad2[2];
} EndingPanel;

typedef struct EndingSize {
    f32 width;
    f32 height;
} EndingSize;

typedef struct EndingLayer {
    f32 z;
    f32 alpha;
    s32 id;
    s32 sub;
    f32 x;
    f32 y;
} EndingLayer;

typedef struct EndingWork {
    s32 unk00;
    u32 timer;
    s32 unk08;
    s32 unk0C;
    u32 active;
    s32 frames;
    s32 moving;
    f32 speed;
    s32 table[0x24];
    EndingLayer layers[7];
} EndingWork;

typedef struct EndingObject {
    u8 pad00[0x18];
    u8 flags;
    u8 state;
    u8 pad1A[0x24 - 0x1A];
    EndingWork *work;
} EndingObject;

typedef struct EndingTexture {
    void *unk00;
    void *table;
} EndingTexture;

typedef struct EndingController {
    u8 pad00[8];
    u32 buttons;
} EndingController;

extern EndingTexture ending_pictures[0x24];
extern EndingController *pad_record_table[];
extern void *ending_music_stream; /* m04s stream handle */

extern void ending_draw_textured_quad(void *table, const EndingSize *size, u32 color,
                        u16 index, u32 flags, f32 x, f32 y, f32 z);
extern void ending_draw_rect_quad(void *resource, f32 x_offset, f32 y_offset,
                        f32 depth, const EndingRect *rect, u32 flags);
extern void ending_fill_credit_entries(EndingObject *obj);
extern void *audio_stream_request_mode1_large(int type, int rate, int channels, int arg3,
                         int arg4, int arg5, const char *path);
extern int audio_stream_always_ready(void *handle);
extern void audio_stream_start_by_handle(void *handle);
extern int sound_handle_is_playing(void *handle);
extern void sound_handle_stop_longest_fade(int mode);

static const EndingRect ending_layer_rects[18] = {
    {0, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {0, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {1, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {1, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {2, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {2, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {3, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {3, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {4, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {4, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {5, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {5, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {6, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {6, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {7, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {7, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {8, {0.0f, 0.0f, 256.0f, 256.0f, 0.0f, 0.0f, 1.0f, 1.0f}},
    {9, {0.0f, 0.0f, 128.0f, 128.0f, 0.0f, 0.0f, 1.0f, 1.0f}},
};

static const s32 ending_credit_entry_kinds[22] = {
    0x08, 0x13, 0x09, 0x14, 0x0A, 0x15, 0x0B, 0x16, 0x17, 0x0C, 0x0D,
    0x19, 0x0E, 0x18, 0x1A, 0x0F, 0x12, 0x11, 0x10, 0x1B, 0x1D, 0x1C,
};

static const EndingPanel ending_panel_pictures[34] = {
    {0x00, {0, 1, 3, 4}, 0, {2, 5}},
    {0x01, {0, 1, 2, 3}, 0, {2, 5}},
    {0x02, {0, 1, 2, 3}, 0, {2, 5}},
    {0x03, {0, 1, 2, 3}, 0, {2, 5}},
    {0x04, {0, 1, 2, 3}, 0, {2, 5}},
    {0x05, {0, 1, 2, 3}, 0, {2, 5}},
    {0x06, {0, 1, 2, 3}, 0, {2, 5}},
    {0x07, {0, 1, 2, 3}, 0, {2, 5}},
    {0x08, {0, 1, 2, 3}, 0, {2, 5}},
    {0x09, {0, 1, 2, 3}, 0, {2, 5}},
    {0x0A, {0, 1, 2, 3}, 0, {2, 5}},
    {0x0B, {0, 1, 2, 3}, 0, {2, 5}},
    {0x0C, {0, 1, 2, 3}, 0, {2, 5}},
    {0x0D, {0, 1, 2, 3}, 0, {2, 5}},
    {0x0E, {0, 1, 2, 3}, 0, {2, 5}},
    {0x0F, {0, 1, 2, 3}, 0, {2, 5}},
    {0x10, {0, 1, 2, 3}, 0, {2, 5}},
    {0x11, {0, 1, 2, 3}, 0, {2, 5}},
    {0x12, {0, 1, 2, 3}, 0, {2, 5}},
    {0x13, {0, 1, 2, 3}, 0, {2, 5}},
    {0x14, {0, 1, 2, 3}, 0, {2, 5}},
    {0x15, {0, 1, 2, 3}, 0, {2, 5}},
    {0x16, {0, 1, 2, 3}, 0, {2, 5}},
    {0x17, {0, 1, 2, 3}, 0, {2, 5}},
    {0x18, {0, 1, 2, 3}, 0, {2, 5}},
    {0x19, {0, 1, 2, 3}, 0, {2, 5}},
    {0x1A, {0, 1, 2, 3}, 0, {2, 5}},
    {0x1B, {0, 1, 2, 3}, 0, {2, 5}},
    {0x1C, {0, 1, 2, 3}, 0, {2, 5}},
    {0x1D, {0, 1, 2, 3}, 0, {2, 5}},
    {0x1E, {0, 1, 2, 3}, 0, {2, 5}},
    {0x1F, {0, 1, 2, 3}, 0, {2, 5}},
    {0x20, {0, 1, 2, 3}, 0, {2, 5}},
    {0x21, {0, 1, 3, 4}, 0x21, {2, 5}},
};

static const EndingSize ending_quad_corners[3] = {
    {256.0f, 256.0f},
    {128.0f, 128.0f},
    {64.0f, 64.0f},
};

/*
 * Matching-only constant-order aid (dropped by the function selector): the unit's first
 * function, ending_task_step, uses these three pooled strings before this one.
 */
const char *fn_801C9198_strings(int i)
{
    if (i == 0) {
        return "/ending/sr.mll";
    }
    if (i == 1) {
        return "/ending/srok.mll";
    }
    return "/ending/staff.mld";
}

static inline u32 ending_color(f32 alpha)
{
    return ((u8)(255.0f * alpha) << 24) | 0xFFFFFF;
}

static inline void ending_draw_panel(EndingLayer *layer)
{
    f32 z;
    u32 color;
    u16 id;
    z = layer->z;
    color = ending_color(layer->alpha);
    id = layer->id;

    ending_draw_textured_quad(ending_pictures[ending_panel_pictures[id].tex].table, &ending_quad_corners[0], color,
                ending_panel_pictures[id].quad[0], 1, 0.0f, 0.0f, z);
    ending_draw_textured_quad(ending_pictures[ending_panel_pictures[id].tex].table, &ending_quad_corners[0], color,
                ending_panel_pictures[id].quad[1], 1, 256.0f, 0.0f, 0.0001f + z);
    ending_draw_textured_quad(ending_pictures[ending_panel_pictures[id].tex].table, &ending_quad_corners[0], color,
                ending_panel_pictures[id].quad[2], 1, 0.0f, 256.0f, 0.0002f + z);
    ending_draw_textured_quad(ending_pictures[ending_panel_pictures[id].tex].table, &ending_quad_corners[0], color,
                ending_panel_pictures[id].quad[3], 1, 256.0f, 256.0f, 0.0003f + z);
    ending_draw_textured_quad(ending_pictures[ending_panel_pictures[id].tex2].table, &ending_quad_corners[0], color,
                ending_panel_pictures[id].quad2[0], 1, 512.0f, 0.0f, 0.0004f + z);
    ending_draw_textured_quad(ending_pictures[ending_panel_pictures[id].tex2].table, &ending_quad_corners[0], color,
                ending_panel_pictures[id].quad2[1], 1, 512.0f, 256.0f, 0.0005f + z);
}

void ending_credits(EndingObject *obj)
{
    f32 x;
    f32 y;
    f32 z;
    int i;
    u32 color;
    const EndingRect *rect;

    if (obj->work->active != 0) {
        obj->work->frames++;
    }
    if (0.0f != obj->work->speed) {
        obj->work->moving++;
    }

    switch (obj->state) {
    case 0:
    case 0xFE:
        sound_handle_stop_longest_fade(1);
        ending_music_stream = audio_stream_request_mode1_large(1, 0xAC44, 2, 0, 0, 0, "/sound/m04s.p16");
        obj->state = 1;
        obj->work->frames = 0;
        break;
    case 1:
        if (audio_stream_always_ready(ending_music_stream) == 1) {
            obj->state = 2;
            ending_fill_credit_entries(obj);
            obj->work->unk08 = 0;
            obj->work->unk00 = 0;
            obj->work->layers[5].z = 0.1f;
            obj->work->layers[5].id = 0;
            obj->work->layers[5].alpha = 0.0f;
            obj->work->layers[5].x = 352.0f;
            obj->work->layers[5].y = 32.0f;
            obj->work->layers[6].z = 0.15f;
            obj->work->layers[6].id = 0x10;
            obj->work->layers[6].alpha = 0.0f;
            obj->work->layers[6].x = 352.0f;
            obj->work->layers[6].y = -7512.0f;
            obj->work->layers[2].z = 0.03f;
            obj->work->layers[2].id = 0;
            obj->work->layers[2].alpha = 0.0f;
            obj->work->layers[2].x = 0.0f;
            obj->work->layers[2].y = 0.0f;
            obj->work->layers[3].z = 0.04f;
            obj->work->layers[3].id = 0;
            obj->work->layers[3].alpha = 0.0f;
            obj->work->layers[3].x = 0.0f;
            obj->work->layers[3].y = 0.0f;
            obj->work->layers[4].z = 0.05f;
            obj->work->layers[4].id = 0;
            obj->work->layers[4].alpha = 0.0f;
            obj->work->layers[4].x = 0.0f;
            obj->work->layers[4].y = 0.0f;
            obj->work->layers[0].z = 0.06f;
            obj->work->layers[0].sub = 0;
            obj->work->layers[0].id = obj->work->table[obj->work->layers[0].sub];
            obj->work->layers[0].alpha = 0.0f;
            obj->work->layers[0].x = 0.0f;
            obj->work->layers[0].y = 0.0f;
            obj->work->layers[1].z = 0.07f;
            obj->work->layers[1].sub = 1;
            obj->work->layers[1].id = obj->work->table[obj->work->layers[1].sub];
            obj->work->layers[1].alpha = 0.0f;
            obj->work->layers[1].x = 0.0f;
            obj->work->layers[1].y = 0.0f;
            obj->work->frames = 0;
            obj->work->active = 1;
            obj->work->moving = 0;
            obj->work->speed = 1.0f;
        }
        break;
    case 2:
        obj->work->layers[0].alpha += 0.016666668f;
        obj->work->layers[5].alpha = obj->work->layers[6].alpha = obj->work->layers[0].alpha;
        if (obj->work->layers[0].alpha >= 1.0f) {
            obj->work->layers[0].alpha = 1.0f;
            obj->work->layers[6].alpha = 1.0f;
            obj->work->layers[5].alpha = 1.0f;
            obj->state = 3;
            obj->work->timer = 0xC5;
            audio_stream_start_by_handle(ending_music_stream);
        }
        break;
    case 3:
        if (--obj->work->timer == 0) {
            if (obj->work->layers[1].sub == 0x21) {
                obj->state = 6;
            } else if (0.0f == obj->work->layers[1].alpha) {
                obj->state = 4;
            } else {
                obj->state = 5;
            }
        }
        break;
    case 4:
        if ((obj->work->layers[1].alpha += 0.023f) >= 1.0f) {
            obj->work->layers[1].alpha = 1.0f;
            obj->state = 3;
            obj->work->timer = 0xC5;
            obj->work->layers[0].sub += 2;
            obj->work->layers[0].id = obj->work->table[obj->work->layers[0].sub];
            if (obj->work->layers[0].sub == 0x22) {
                obj->work->layers[0].id = 0;
            }
        }
        break;
    case 5:
        if ((obj->work->layers[1].alpha -= 0.023f) <= 0.0f) {
            obj->work->layers[1].alpha = 0.0f;
            obj->state = 3;
            obj->work->timer = 0xC5;
            obj->work->layers[1].sub += 2;
            obj->work->layers[1].id = obj->work->table[obj->work->layers[1].sub];
            if (obj->work->layers[1].sub == 0x23) {
                obj->work->layers[1].id = 0;
            }
        }
        break;
    case 6:
        obj->work->layers[0].alpha -= 0.01f;
        obj->work->layers[5].alpha = obj->work->layers[6].alpha = obj->work->layers[0].alpha;
        if (obj->work->layers[0].alpha <= 0.0f) {
            obj->state = 7;
            obj->work->layers[0].z = 0.001f;
            obj->work->layers[0].id = 0x21;
            obj->work->layers[0].alpha = 0.0f;
            obj->work->layers[0].x = 0.0f;
            obj->work->layers[0].y = 0.0f;
            obj->work->layers[2].z = 0.003f;
            obj->work->layers[2].id = 0;
            obj->work->layers[2].alpha = 0.0f;
            obj->work->layers[2].x = 48.0f;
            obj->work->layers[2].y = 235.0f;
            obj->work->layers[3].z = 0.003f;
            obj->work->layers[3].id = 1;
            obj->work->layers[3].alpha = 0.0f;
            obj->work->layers[3].x = 48.0f;
            obj->work->layers[3].y = 235.0f;
            obj->work->layers[4].z = 0.004f;
            obj->work->layers[4].id = 1;
            obj->work->layers[4].alpha = 0.0f;
            obj->work->layers[4].x = 48.0f;
            obj->work->layers[4].y = 235.0f;
            obj->work->layers[1].z = 0.002f;
            obj->work->layers[1].id = 0x11;
            obj->work->layers[1].alpha = 0.0f;
            obj->work->layers[1].x = 256.0f;
            obj->work->layers[1].y = 176.0f;
        }
        break;
    case 7:
        if ((obj->work->layers[0].alpha += 0.01f) >= 1.0f) {
            obj->state = 8;
            obj->work->layers[0].alpha = 1.0f;
            obj->work->timer = 0x10E;
        }
        obj->work->layers[2].alpha = obj->work->layers[4].alpha = obj->work->layers[0].alpha;
        break;
    case 8:
        if (obj->work->timer != 0) {
            obj->work->timer--;
        } else {
            obj->work->layers[2].alpha -= 0.01f;
            obj->work->layers[3].alpha += 0.01f;
            if (obj->work->layers[2].alpha <= 0.0f) {
                obj->state = 9;
                obj->work->layers[2].id = 2;
                obj->work->layers[2].alpha = 0.0f;
                obj->work->layers[3].alpha = 1.0f;
                obj->work->timer = 0x10E;
            }
        }
        break;
    case 9:
        if (obj->work->timer != 0) {
            obj->work->timer--;
        } else {
            obj->work->layers[3].alpha -= 0.01f;
            obj->work->layers[2].alpha += 0.01f;
            if (obj->work->layers[3].alpha <= 0.0f) {
                obj->state = 10;
                obj->work->layers[2].alpha = 1.0f;
                obj->work->layers[3].alpha = 0.0f;
                obj->work->timer = 0x168;
            }
        }
        break;
    case 10:
        if (obj->work->timer != 0) {
            obj->work->timer--;
        } else {
            obj->work->layers[0].alpha -= 0.006666667f;
            obj->work->layers[2].alpha = obj->work->layers[4].alpha = obj->work->layers[0].alpha;
            if (obj->work->layers[0].alpha <= 0.0f) {
                obj->work->layers[0].alpha = 0.0f;
                obj->state = 11;
                obj->work->layers[2].alpha = obj->work->layers[4].alpha = obj->work->layers[0].alpha;
            }
        }
        break;
    case 11:
        if ((obj->work->layers[1].alpha += 0.01f) >= 1.0f) {
            obj->work->layers[1].alpha = 1.0f;
            obj->state = 12;
            obj->work->timer = 0x96;
        }
        break;
    case 12:
        if (sound_handle_is_playing(ending_music_stream) == 0 && obj->work->timer-- == 0) {
            obj->state = 13;
            obj->work->active = 0;
        }
        break;
    case 13:
        if ((obj->work->layers[1].alpha -= 0.005f) <= 0.0f) {
            obj->state = 14;
        }
        break;
    case 14:
        obj->state = 0xFF;
        /* fallthrough */
    case 0xFF:
        obj->flags |= 0x40;
        return;
    case 15:
        if (pad_record_table[0]->buttons & 0x100) {
            obj->state = 0;
        }
        break;
    }

    switch (obj->state) {
    case 2:
    case 3:
    case 4:
    case 5:
        if (0.0f != obj->work->speed) {
            if (obj->work->layers[5].y <= 8100.0f) {
                obj->work->layers[5].y += obj->work->speed;
            } else {
                obj->work->speed = 0.0f;
            }
            if (obj->work->layers[6].y <= 336.0f) {
                obj->work->layers[6].y += obj->work->speed;
            }
        }
        /* fallthrough */
    case 6:
        ending_draw_panel(&obj->work->layers[0]);
        ending_draw_panel(&obj->work->layers[1]);
        if (obj->work->layers[1].id == 1) {
            ending_draw_panel(&obj->work->layers[0]);
        }
        rect = ending_layer_rects;
        y = 512.0f - obj->work->layers[5].y;
        color = ((u8)(255.0f * obj->work->layers[5].alpha) << 24) | 0xFFFFFF;
        z = obj->work->layers[5].z;
        x = obj->work->layers[5].x;
        for (i = 0; i < 15; i++) {
            ending_draw_rect_quad(ending_pictures[0x23].table, x, y, z, rect, color);
            y += 512.0f;
            rect++;
        }
        if (obj->work->layers[6].id >= 0) {
            ending_draw_rect_quad(ending_pictures[0x23].table, obj->work->layers[6].x,
                        512.0f - obj->work->layers[6].y, obj->work->layers[6].z,
                        &ending_layer_rects[(u16)obj->work->layers[6].id],
                        ending_color(obj->work->layers[6].alpha));
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10: {
        f32 pz;
        f32 qz;
        f32 x1;
        f32 z1;
        f32 x2;
        f32 z2;
        f32 y;
        u32 pcolor;
        u32 qcolor;
        u32 color;
        u16 id;

        pz = obj->work->layers[0].z;
        pcolor = ending_color(obj->work->layers[0].alpha);
        id = obj->work->layers[0].id;
        ending_draw_textured_quad(ending_pictures[ending_panel_pictures[id].tex].table, &ending_quad_corners[0], pcolor,
                    ending_panel_pictures[id].quad[0], 1, 0.0f, 0.0f, pz);
        ending_draw_textured_quad(ending_pictures[ending_panel_pictures[id].tex].table, &ending_quad_corners[0], pcolor,
                    ending_panel_pictures[id].quad[1], 1, 256.0f, 0.0f, 0.0001f + pz);
        ending_draw_textured_quad(ending_pictures[ending_panel_pictures[id].tex].table, &ending_quad_corners[0], pcolor,
                    ending_panel_pictures[id].quad[2], 1, 0.0f, 256.0f, 0.0002f + pz);
        ending_draw_textured_quad(ending_pictures[ending_panel_pictures[id].tex].table, &ending_quad_corners[0], pcolor,
                    ending_panel_pictures[id].quad[3], 1, 256.0f, 256.0f, 0.0003f + pz);
        ending_draw_textured_quad(ending_pictures[ending_panel_pictures[id].tex2].table, &ending_quad_corners[0], pcolor,
                    ending_panel_pictures[id].quad2[0], 1, 512.0f, 0.0f, 0.0004f + pz);
        ending_draw_textured_quad(ending_pictures[ending_panel_pictures[id].tex2].table, &ending_quad_corners[0], pcolor,
                    ending_panel_pictures[id].quad2[1], 1, 512.0f, 256.0f, 0.0005f + pz);
        qz = obj->work->layers[4].z;
        qcolor = ending_color(obj->work->layers[4].alpha);
        ending_draw_textured_quad(ending_pictures[0x22].table, &ending_quad_corners[2], qcolor, 0, 1,
                    32.0f, 32.0f, qz);
        ending_draw_textured_quad(ending_pictures[0x22].table, &ending_quad_corners[2], qcolor, 1, 1,
                    96.0f, 32.0f, 0.001f + qz);
        ending_draw_textured_quad(ending_pictures[0x22].table, &ending_quad_corners[2], qcolor, 2, 1,
                    160.0f, 32.0f, 0.002f + qz);
        ending_draw_textured_quad(ending_pictures[0x22].table, &ending_quad_corners[2], qcolor, 3, 1,
                    224.0f, 32.0f, 0.003f + qz);
        z1 = obj->work->layers[3].z;
        color = ending_color(obj->work->layers[3].alpha);
        id = obj->work->layers[3].id;
        y = obj->work->layers[3].y;
        x1 = obj->work->layers[3].x;
        switch (id) {
        case 0: {
            f32 top = 20.0f + y;
            ending_draw_textured_quad(ending_pictures[0x21].table, &ending_quad_corners[0], color, 6, 1, x1, top, z1);
            ending_draw_textured_quad(ending_pictures[0x21].table, &ending_quad_corners[0], color, 7, 1,
                        256.0f + x1, top, 0.001f + z1);
            break;
        }
        case 1: {
            f32 top = 20.0f + y;
            ending_draw_textured_quad(ending_pictures[0x21].table, &ending_quad_corners[0], color, 8, 1, x1, top, z1);
            ending_draw_textured_quad(ending_pictures[0x21].table, &ending_quad_corners[0], color, 9, 1,
                        256.0f + x1, top, 0.001f + z1);
            break;
        }
        case 2: {
            f32 top = 20.0f + y;
            ending_draw_textured_quad(ending_pictures[0x21].table, &ending_quad_corners[0], color, 10, 1, x1, top, z1);
            ending_draw_textured_quad(ending_pictures[0x21].table, &ending_quad_corners[0], color, 11, 1,
                        256.0f + x1, top, 0.001f + z1);
            break;
        }
        }
        z2 = obj->work->layers[2].z;
        color = ending_color(obj->work->layers[2].alpha);
        id = obj->work->layers[2].id;
        y = obj->work->layers[2].y;
        x2 = obj->work->layers[2].x;
        switch (id) {
        case 0: {
            f32 top = 20.0f + y;
            ending_draw_textured_quad(ending_pictures[0x21].table, &ending_quad_corners[0], color, 6, 1, x2, top, z2);
            ending_draw_textured_quad(ending_pictures[0x21].table, &ending_quad_corners[0], color, 7, 1,
                        256.0f + x2, top, 0.001f + z2);
            break;
        }
        case 1: {
            f32 top = 20.0f + y;
            ending_draw_textured_quad(ending_pictures[0x21].table, &ending_quad_corners[0], color, 8, 1, x2, top, z2);
            ending_draw_textured_quad(ending_pictures[0x21].table, &ending_quad_corners[0], color, 9, 1,
                        256.0f + x2, top, 0.001f + z2);
            break;
        }
        case 2: {
            f32 top = 20.0f + y;
            ending_draw_textured_quad(ending_pictures[0x21].table, &ending_quad_corners[0], color, 10, 1, x2, top, z2);
            ending_draw_textured_quad(ending_pictures[0x21].table, &ending_quad_corners[0], color, 11, 1,
                        256.0f + x2, top, 0.001f + z2);
            break;
        }
        }
        break;
    }
    case 11:
    case 12:
    case 13:
        ending_draw_rect_quad(ending_pictures[0x23].table, obj->work->layers[1].x, obj->work->layers[1].y,
                    obj->work->layers[1].z, &ending_layer_rects[(u16)obj->work->layers[1].id],
                    ending_color(obj->work->layers[1].alpha));
        break;
    }
}
