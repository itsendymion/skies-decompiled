typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8010B78CNode {
    struct Fn8010B78CNode *next_00;
    u32 *resource_04;
} Fn8010B78CNode;

typedef struct Fn8010B78CState {
    s16 field_00;
    s16 field_02;
    f32 field_04;
    f32 field_08;
    u32 field_0C;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    s16 field_16;
    u8 pad_18[0x18];
    s16 field_30;
    s16 field_32;
    u8 pad_34[2];
    s16 field_36;
    s16 field_38;
    s16 field_3A;
    s16 field_3C;
    s16 field_3E;
    Fn8010B78CNode *head_40;
    Fn8010B78CNode *tail_44;
    u32 color_48;
    f32 field_4C;
    f32 field_50;
    u16 field_54;
    u8 field_56;
} Fn8010B78CState;

extern const f32 lbl_80349C88;
extern const f32 lbl_80349C8C;
extern void arena_free_list0_clone(void *resource);

void message_window_free_nodes(Fn8010B78CState *state) {
    Fn8010B78CNode *node;
    Fn8010B78CNode *current;

    if (state->field_3E != 0) {
        node = state->head_40;
        while (node != 0) {
            current = node;
            node = current->next_00;
            if (current->resource_04 != 0) {
                if (*current->resource_04 == 1) {
                    *current->resource_04 = 2;
                }
            }
            arena_free_list0_clone(current);
        }
        state->field_3E = 0;
        state->tail_44 = 0;
        state->head_40 = 0;
    }
    state->color_48 = 0xFFC0C0C0;
    state->field_3C = 1;
    state->field_4C = lbl_80349C8C;
    state->field_50 = lbl_80349C8C;
    state->field_00 = 0;
    state->field_10 = 0x20;
    state->field_12 = 0x178;
    state->field_02 = 0;
    state->field_14 = 10;
    state->field_16 = 10;
    state->field_30 = 0;
    state->field_32 = -24;
    state->field_04 = lbl_80349C88;
    state->field_36 = 0;
    state->field_38 = 0;
    state->field_56 = 0;
    state->field_54 = 0;
    state->field_3A = 0;
}
