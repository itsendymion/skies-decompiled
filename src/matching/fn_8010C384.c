typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ListNode {
    struct ListNode *next_00;
    char pad_04[4];
    u32 color_08;
    char pad_0C[8];
    u16 active_14;
    char pad_16[2];
    s16 span_18;
} ListNode;

void message_window_highlight_line(ListNode *node, s32 slots, s16 amount) {
    s32 remaining;

    remaining = amount;
    while (node != 0) {
        if (node->active_14 == 0) {
            break;
        }
        node = node->next_00;
        remaining--;
    }

    while (node != 0 && remaining > 0) {
        if (node->active_14 == 0) {
            if (slots == 0) {
                node->color_08 = 0xFFC0C021;
            } else {
                node->color_08 = 0xFFC0C0C0;
            }
            remaining -= node->span_18;
            slots--;
        } else {
            remaining--;
        }
        node = node->next_00;
    }
}
