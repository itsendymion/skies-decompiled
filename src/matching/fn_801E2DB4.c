typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef float f32;

typedef struct Fn801E2DB4Header {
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
} Fn801E2DB4Header;

typedef struct Fn801E2DB4Node {
    Fn801E2DB4Header header;
    s32 state;
    struct Fn801E2DB4Node *next;
    u16 length;
    u16 text[1];
} Fn801E2DB4Node;

extern Fn801E2DB4Node *text_allocate_record(const char *text, s32 limit);
extern Fn801E2DB4Header text_style;
extern s32 text_queue_count;
extern Fn801E2DB4Node *text_queue_tail;
extern Fn801E2DB4Node *text_queue_head;

Fn801E2DB4Node *text_queue_limited(s32 x, s32 y, const char *text, s32 limit) {
    Fn801E2DB4Node *node;

    if (text == 0) {
        node = 0;
    } else {
        node = text_allocate_record(text, limit);
        if (node != 0) {
            node->state = 0;
            node->header = text_style;
            node->header.field_04 = (f32)(s16)x;
            node->header.field_08 = (f32)(s16)y;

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
    }

    return node;
}
