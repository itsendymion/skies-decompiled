typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct VaList {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start(arguments, format) \
    ((void)format, __builtin_va_info(&arguments))

typedef struct TextAddDebugLineHeader {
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
} TextAddDebugLineHeader;

typedef struct TextAddDebugLineNode {
    TextAddDebugLineHeader header;
    s32 state;
    struct TextAddDebugLineNode *next;
} TextAddDebugLineNode;

extern int fn_8025CC04(char *string, const char *format, void *arguments);
extern TextAddDebugLineNode *text_allocate_record_for_string(const char *text);
extern TextAddDebugLineHeader text_style;
extern int text_queue_count;
extern TextAddDebugLineNode *text_queue_tail;
extern TextAddDebugLineNode *text_queue_head;

TextAddDebugLineNode *text_add_debug_line(s16 x, s16 y, const char *format, ...) {
    char buffer[0x100];
    VaList arguments;
    TextAddDebugLineNode *node;

    va_start(arguments, format);
    fn_8025CC04(buffer, format, arguments);
    if (buffer == 0) {
        return 0;
    }
    node = text_allocate_record_for_string(buffer);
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
