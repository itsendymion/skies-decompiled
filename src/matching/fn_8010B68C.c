typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct MessageWindowDropShownNodesNode {
    struct MessageWindowDropShownNodesNode *next_00;
    void *resource_04;
    u32 field_08;
    float field_0C;
    float field_10;
    u16 active_14;
    s16 field_16;
    s16 span_18;
} MessageWindowDropShownNodesNode;

typedef struct MessageWindowDropShownNodesStateTail {
    s16 field_36;
    s16 field_38;
    s16 field_3A;
    s16 field_3C;
    s16 count_3E;
} MessageWindowDropShownNodesStateTail;

#define STATE_TAIL(state) ((MessageWindowDropShownNodesStateTail *)((u8 *)(state) + 0x36))

typedef struct MessageWindowDropShownNodesStateList {
    MessageWindowDropShownNodesNode *head_40;
    MessageWindowDropShownNodesNode *tail_44;
} MessageWindowDropShownNodesStateList;

#define STATE_LIST(state) ((MessageWindowDropShownNodesStateList *)((u8 *)(state) + 0x40))

extern void arena_free_list0_clone(void *resource);

s16 message_window_drop_shown_nodes(void *state, s32 amount) {
    MessageWindowDropShownNodesNode *node;
    MessageWindowDropShownNodesNode *current;
    s32 remaining;

    remaining = amount;
    if (STATE_TAIL(state)->count_3E != 0) {
        node = STATE_LIST(state)->head_40;
        while (node != 0 && (s16)remaining > 0) {
            current = node;
            node = current->next_00;
            if (current->active_14 != 0) {
                if (current->resource_04 != 0) {
                    if (*(u32 *)current->resource_04 == 1) {
                        *(u32 *)current->resource_04 = 2;
                    }
                }
                remaining--;
                STATE_TAIL(state)->count_3E--;
                arena_free_list0_clone(current);
            } else if ((s16)remaining >= current->span_18) {
                remaining -= current->span_18;
                STATE_TAIL(state)->count_3E--;
                arena_free_list0_clone(current);
            } else {
                node = current;
                break;
            }
        }
        STATE_LIST(state)->head_40 = node;
    }
    STATE_TAIL(state)->field_36 -= (s16)(amount - remaining);
    return amount - remaining;
}
