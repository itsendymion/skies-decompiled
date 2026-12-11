typedef unsigned char u8;
typedef signed int s32;

typedef struct SequencePanelRunNodeSub {
    s32 mode;
    u8 pad4[0x4];
    void* handle;
} SequencePanelRunNodeSub;

typedef struct SequencePanelRunNodeObj {
    s32 state;
    u8 pad4[0xB8];
    SequencePanelRunNodeSub* sub;
} SequencePanelRunNodeObj;

typedef struct SequencePanelRunNodeState {
    u8 pad0[0x18];
    u8 flags;
    u8 state;
    u8 pad1A[0xA];
    SequencePanelRunNodeObj* obj;
} SequencePanelRunNodeState;

extern int reset_in_progress;

extern void node_panel_record_step(void*);
extern void panel_record_update_corners(void*);
struct Fn80199BC4Menu;
extern void menu_node_draw_sprite_layers(struct Fn80199BC4Menu *menu);
extern void sequence_panel_draw_counters_alt(SequencePanelRunNodeObj*);
extern void sequence_panel_draw_counters(SequencePanelRunNodeObj*);
extern void sequence_panel_draw_item_page(SequencePanelRunNodeObj*);
extern void arena_free_list0_clone(void*);
extern void menu_node_free_record(SequencePanelRunNodeObj*);

void sequence_panel_run_node(SequencePanelRunNodeState* state) {
    SequencePanelRunNodeObj* obj;
    void* base;
    SequencePanelRunNodeSub* sub;

    obj = state->obj;
    sub = obj->sub;
    base = (void*)((u8*)obj + 0x8);

    if (reset_in_progress != 0) {
        state->state = 0xFF;
    }

    switch (state->state) {
    case 0:
    case 0xFE:
        state->state = 1;
        sub->handle = 0;
        /* fallthrough */
    case 1:
        node_panel_record_step(base);
        panel_record_update_corners(base);
        if (state->obj->state == 1) {
            menu_node_draw_sprite_layers((struct Fn80199BC4Menu *)state->obj);
            switch (sub->mode) {
            case 0:
                sequence_panel_draw_counters_alt(state->obj);
                break;
            case 1:
                sequence_panel_draw_counters(state->obj);
                break;
            case 2:
                sequence_panel_draw_item_page(state->obj);
                break;
            }
        }
        break;
    case 0x64:
        state->state = 0xFF;
        break;
    case 0xFF:
        if (sub->handle != 0) {
            arena_free_list0_clone(sub->handle);
            sub->handle = 0;
        }
        menu_node_free_record(state->obj);
        state->flags |= 0x40;
        break;
    }
}
