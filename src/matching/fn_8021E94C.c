typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Pair { s16 to; s16 from; } Pair;
typedef struct RGB { u8 channel[3]; } RGB;

void status_window_blend_blink_colours(u32 *colors, s16 value, u32 alpha)
{
    RGB *to;
    RGB *from;
    s32 from0;
    s32 from1;
    s32 from2;
    RGB palette[4] = {{{0, 255, 0}}, {{255, 255, 0}}, {{0, 100, 255}}, {{255, 0, 255}}};
    Pair pairs[4];
    s16 delta[3];
    u8 rgb[3];
    s16 fraction;
    s16 next;
    s16 current;
    s16 after;
    s16 last;
    s32 i;
    Pair *pair;
    s32 step0;
    s32 step1;
    s16 *d;
    u8 *out;

    next = (value + 10) / 10 % 4;
    current = value / 10;
    after = (value + 20) / 10 % 4;
    last = (value + 30) / 10 % 4;
    pairs[0].to = next;
    pairs[0].from = current;
    pairs[1].to = after;
    pairs[1].from = next;
    pairs[2].to = last;
    pairs[2].from = after;
    pairs[3].to = current;
    pairs[3].from = last;
    fraction = value % 10;

    d = delta;
    out = rgb;
    pair = pairs;
    for (i = 0; i < 4; i++) {
        from = palette;
        step0 = pair->to;
        to = from;
        step1 = pair->from;
        pair++;
        from += step1;
        to += step0;

        from0 = from->channel[0];
        from1 = from->channel[1];
        from2 = from->channel[2];
        d[0] = (to->channel[0] - from0) / 10;
        d[1] = (to->channel[1] - from1) / 10;
        d[2] = (to->channel[2] - from2) / 10;
        out[0] = from0 + fraction * d[0];
        out[1] = from1 + fraction * d[1];
        out[2] = from2 + fraction * d[2];
        colors[i] = alpha << 24 | out[0] << 16 | out[1] << 8 | out[2];
    }
}
