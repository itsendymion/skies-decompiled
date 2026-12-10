typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn8009766CNode {
    u8 pad0[0x24];
    void *field_24;
} Fn8009766CNode;

typedef struct Fn8009766CState {
    u8 pad0[0x108];
    s32 field_108;
    u8 pad10C[0x1C];
    s32 field_128;
} Fn8009766CState;

extern s16 camera_task_stopped;
extern s32 camera_both_triggers_latch;
extern void *task_layer6;
extern Fn8009766CState field_camera_state;

void field_camera_task(void);
Fn8009766CNode *task_create_after_parent(void *arg0, void (*arg1)(void));

s32 field_camera_task_create(void) {
    Fn8009766CNode *node;
    s32 result;

    if (camera_task_stopped == 0) {
        return 0;
    }

    result = 0;
    camera_both_triggers_latch = result;
    node = task_create_after_parent(task_layer6, field_camera_task);
    if (node != 0) {
        node->field_24 = &field_camera_state;
        result = 1;
        field_camera_state.field_108 = 0;
        field_camera_state.field_128 = 0;
        camera_task_stopped = 0;
    }

    return result;
}
