typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef float f32;

typedef struct TextQueueAtPositionHeader {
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
} TextQueueAtPositionHeader;

typedef struct TextQueueAtPositionNode {
    TextQueueAtPositionHeader header;
    s32 state;
    struct TextQueueAtPositionNode *next;
    u16 length;
    u16 text[1];
} TextQueueAtPositionNode;

extern TextQueueAtPositionNode *text_allocate_record_for_string(const char *text);
extern TextQueueAtPositionHeader text_style;
extern s32 text_queue_count;
extern TextQueueAtPositionNode *text_queue_tail;
extern TextQueueAtPositionNode *text_queue_head;

TextQueueAtPositionNode *text_queue_at_position(s32 x, s32 y, const char *text) {
    TextQueueAtPositionNode *node;

    if (text == 0) {
        return 0;
    }

    node = text_allocate_record_for_string(text);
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

    return node;
}
