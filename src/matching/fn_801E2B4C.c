typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct TextHeader {
    s32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0C;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
} TextHeader;

typedef struct TextNode {
    TextHeader header;
    s32 state;
    struct TextNode *next;
} TextNode;

extern TextNode *text_allocate_record_for_string(const char *text);
extern TextHeader text_style;
extern int text_queue_count;
extern TextNode *text_queue_tail;
extern TextNode *text_queue_head;

static inline TextNode *emit_number(s16 x, s16 y, const char *text) {
    TextNode *node;
    if (text == 0) {
        return 0;
    }
    node = text_allocate_record_for_string(text);
    if (node != 0) {
        node->state = 0;
        node->header = text_style;
        node->header.field_04 = (f32)x;
        node->header.field_08 = (f32)y;
        if (text_queue_count != 0) {
            text_queue_tail->next = node;
            text_queue_tail = node;
        } else {
            text_queue_tail = node;
            text_queue_head = node;
        }
        node->next = 0;
        text_queue_count++;
    }
    return node;
}

static inline s32 number_start(signed char *text, u16 flags, s32 length, s32 width, s32 first) {
    s32 start;
    s32 i;
    signed char *pad;

    if (flags & 0x8000) {
        if (flags & 0x4000) {
            start = length - width;
            if (start < 0) start = 0;
            pad = text + start;
            for (i = start; i < first; i++) *pad++ = ' ';
            if (first < start) start = first;
        } else {
            start = first;
        }
    } else {
        start = length - width;
        if (start < 0) start = 0;
        else if (first < start) start = first;
    }
    return start;
}

TextNode *text_queue_number(s32 x, s32 y, u32 value, u32 packed) {
    signed char text[16];
    u32 divisor;
    u16 flags;
    signed char *digit;
    s32 length;
    s32 first;
    s32 start;
    s32 width;
    flags = packed;
    divisor = 1000000000;
    width = packed & 0x3FFF;
    first = -1;
    length = 0;
    digit = text;
    while (divisor != 0) {
        *digit = value / divisor + '0';
        if (*digit != '0' && first < 0) first = length;
        value %= divisor;
        digit++;
        length++;
        divisor /= 10U;
    }
    if (first < 0) first = length - 1;
    text[length] = 0;
    start = number_start(text, flags, length, width, first);
    return emit_number(x, y, (const char *)text + start);
}
