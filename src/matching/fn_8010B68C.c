typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn8010B68CNode {
    struct Fn8010B68CNode *next_00;
    void *resource_04;
    u32 field_08;
    float field_0C;
    float field_10;
    u16 active_14;
    s16 field_16;
    s16 span_18;
} Fn8010B68CNode;

typedef struct Fn8010B68CStateTail {
    s16 field_36;
    s16 field_38;
    s16 field_3A;
    s16 field_3C;
    s16 count_3E;
} Fn8010B68CStateTail;

#define STATE_TAIL(state) ((Fn8010B68CStateTail *)((u8 *)(state) + 0x36))

typedef struct Fn8010B68CStateList {
    Fn8010B68CNode *head_40;
    Fn8010B68CNode *tail_44;
} Fn8010B68CStateList;

#define STATE_LIST(state) ((Fn8010B68CStateList *)((u8 *)(state) + 0x40))

extern void arena_free_list0_clone(void *resource);

s16 message_window_drop_shown_nodes(void *state, s32 amount) {
    Fn8010B68CNode *node;
    Fn8010B68CNode *current;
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
