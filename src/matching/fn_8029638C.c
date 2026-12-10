typedef unsigned int u32;
typedef float f32;

typedef struct InputRecord {
    u32 word0;
    u32 word4;
} InputRecord;

typedef struct Fn80296130Node {
    u32 flags;
    void *field_4;
    u32 field_8;
    u32 field_C;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    struct Fn80296130Node *child;
    struct Fn80296130Node *next;
    f32 value;
} Fn80296130Node;

typedef struct Fn80296130CallbackTable {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_C;
} Fn80296130CallbackTable;

extern void *motion_tree_motion;
extern Fn80296130CallbackTable *node_render_dispatch;

extern void motion_setup_first_record(void *arg0, f32 scale);
extern void motion_walk_tree(Fn80296130Node *node);
extern void vertex_stream_select_state(u32 arg0);
extern void vertex_stream_start(InputRecord *input, f32 value);
extern void vertex_stream_draw_tree(Fn80296130Node *node);

void motion_draw_tree_optionally_streamed(Fn80296130Node *node, void *arg1, InputRecord *input, f32 scale, f32 value, u32 field_C) {
    motion_tree_motion = arg1;

    if (arg1 != 0) {
        motion_setup_first_record(arg1, scale);
    }

    node_render_dispatch->field_C = field_C;

    if (input == 0) {
        motion_walk_tree(node);
    } else {
        vertex_stream_select_state(0);
        vertex_stream_start(input, value);
        vertex_stream_draw_tree(node);
    }
}
