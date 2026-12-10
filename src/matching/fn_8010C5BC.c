typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct TextNode {
    struct TextNode *next;
    u32 reserved_04;
    u32 color;
    f32 scale_x;
    f32 scale_y;
    u16 skip;
    u16 reserved_16;
    s16 length;
    char text[1];
} TextNode;

/* Leading fields of the positioned text record returned by text_queue_limited/fn_801E2A60. */
typedef struct TextDraw {
    u32 color;
    f32 x;
    f32 y;
    f32 depth;
    f32 scale_x;
    f32 scale_y;
} TextDraw;

/* Caller-side view: the limit argument is narrowed to 16 bits at every call (retail extsh after the
 * text address), ABI-equivalent to the accepted s32 definitions. */
extern TextDraw *text_queue_limited(s32 x, s32 y, const char *text, s16 limit);
extern TextDraw *text_queue_at_pen(const char *text, s16 limit);
extern u32 fn_8025A1A4(f32 value);

static inline void apply_style(TextDraw *draw, TextNode *node, f32 alpha)
{
    if (draw != 0) {
        draw->scale_x = node->scale_x;
        draw->scale_y = node->scale_y;
        if (1.0f == alpha) {
            draw->color = node->color;
        } else {
            u32 color = node->color;
            draw->color = (fn_8025A1A4((f32)color * alpha) & 0xFF000000) | (color & 0xFFFFFF);
        }
        draw->depth = -1.02f;
    }
}

void message_window_draw_text(f32 alpha, s32 x, s32 y, TextNode *text, s16 limit)
{
    s32 remaining;
    TextDraw *draw;
    TextNode *node;

    if (0.0f == alpha) {
        return;
    }
    node = text;
    remaining = limit;
    while (node != 0) {
        if (node->skip == 0) {
            break;
        }
        node = node->next;
        remaining--;
    }
    if (node == 0) {
        return;
    }
    if (2.0f != node->scale_x) {
        draw = text_queue_limited(x, y, node->text, remaining);
    } else {
        draw = text_queue_limited((s16)(x + 12), (s16)(y + 12), node->text, remaining);
    }
    apply_style(draw, node, alpha);
    remaining -= node->length;
    node = node->next;
    while (node != 0 && remaining > 0) {
        if (node->skip == 0) {
            draw = text_queue_at_pen(node->text, remaining);
            apply_style(draw, node, alpha);
            remaining -= node->length;
        } else {
            remaining--;
        }
        node = node->next;
    }
}
