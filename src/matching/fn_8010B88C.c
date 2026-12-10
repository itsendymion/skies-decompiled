typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8010B88CNode {
    struct Fn8010B88CNode *next_00;
    void *field_04;
    u32 color_08;
    f32 field_0C;
    f32 field_10;
    u16 active_14;
    s16 field_16;
    s16 span_18;
} Fn8010B88CNode;

typedef struct Fn8010B88CStateTail {
    s16 field_3C;
    s16 field_3E;
    Fn8010B88CNode *head_40;
    Fn8010B88CNode *tail_44;
    u32 color_48;
    f32 field_4C;
    f32 field_50;
} Fn8010B88CStateTail;

#define STATE_TAIL(state) ((Fn8010B88CStateTail *)((u8 *)(state) + 0x3C))

extern Fn8010B88CNode *arena_allocate_tracked(s32 size);

Fn8010B88CNode *message_window_append_text_node(void *state, s32 length) {
    Fn8010B88CNode *node;
    s32 size;

    length--;
    if (length < 0) {
        length = 0;
    }
    size = ((length + 31) / 4) * 4;
    node = arena_allocate_tracked(size);
    if (node != 0) {
        node->color_08 = STATE_TAIL(state)->color_48;
        node->field_0C = STATE_TAIL(state)->field_4C;
        node->field_10 = STATE_TAIL(state)->field_50;
        node->field_16 = STATE_TAIL(state)->field_3C;
        node->active_14 = 0;
        node->span_18 = 0;
        node->next_00 = 0;
        node->field_04 = 0;

        if (STATE_TAIL(state)->field_3E != 0) {
            STATE_TAIL(state)->tail_44->next_00 = node;
            STATE_TAIL(state)->tail_44 = node;
        } else {
            STATE_TAIL(state)->tail_44 = node;
            STATE_TAIL(state)->head_40 = node;
        }
        STATE_TAIL(state)->field_3E++;
    }
    return node;
}
