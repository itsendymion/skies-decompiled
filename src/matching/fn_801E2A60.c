typedef signed int s32;
typedef unsigned short u16;
typedef float f32;

typedef struct TextQueueAtPenHeader {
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
} TextQueueAtPenHeader;

typedef struct TextQueueAtPenNode {
    TextQueueAtPenHeader header;
    s32 state;
    struct TextQueueAtPenNode *next;
    u16 length;
    u16 text[1];
} TextQueueAtPenNode;

extern TextQueueAtPenNode *text_allocate_record(const char *text, s32 limit);
extern TextQueueAtPenHeader text_style;
extern const f32 lbl_8034BF84;
extern s32 text_queue_count;
extern TextQueueAtPenNode *text_queue_tail;
extern TextQueueAtPenNode *text_queue_head;

TextQueueAtPenNode *text_queue_at_pen(const char *text, s32 limit) {
    TextQueueAtPenNode *node;

    if (text == 0) {
        node = 0;
    } else {
        node = text_allocate_record(text, limit);
        if (node != 0) {
            f32 zero = lbl_8034BF84;

            node->state = 0;
            node->header = text_style;
            node->header.field_04 = zero;
            node->header.field_08 = zero;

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

    if (node != 0) {
        node->state = 1;
    }
    return node;
}
