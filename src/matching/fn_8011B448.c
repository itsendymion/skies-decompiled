typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;

typedef struct FadeWipeTaskTask FadeWipeTaskTask;
typedef struct FadeWipeTaskOwner FadeWipeTaskOwner;
typedef struct FadeWipeTaskData FadeWipeTaskData;
typedef struct FadeWipeTaskNode FadeWipeTaskNode;
typedef struct FadeWipeTaskSub FadeWipeTaskSub;

struct FadeWipeTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 timer_1B;
    u8 pad_1C[0x24 - 0x1C];
    FadeWipeTaskOwner *owner_24;
};

struct FadeWipeTaskData {
    u8 pad_00[0x98];
};

struct FadeWipeTaskNode {
    u8 pad_00[0x24];
    FadeWipeTaskData *data_24;
};

struct FadeWipeTaskSub {
    u8 pad_000[0x1A0];
    s32 field_1A0;
};

struct FadeWipeTaskOwner {
    u8 pad_000[0x1D8];
    FadeWipeTaskSub *sub_1D8;
    u8 pad_1DC[0x1FA - 0x1DC];
    s8 byte_1FA;
    s8 byte_1FB;
    u8 pad_1FC[0x25C - 0x1FC];
    FadeWipeTaskData *data_25C;
    u8 pad_260[0x26C - 0x260];
    u8 byte_26C;
};

extern void *fade_wipe_node;
extern s32 fade_wipe_drawing;
extern void *task_layer6;

extern FadeWipeTaskData *arena_allocate_counted_list0(s32 heap, s32 size);
extern void arena_free_list0(void *resource);
extern s32 fade_wipe_build_params(FadeWipeTaskOwner *owner, FadeWipeTaskData *data);
extern void fade_wipe_draw_step(FadeWipeTaskNode *node);
extern void actor_script_state_create(FadeWipeTaskTask *task);
extern void script_handler_install(FadeWipeTaskOwner *owner, s32 id, void (*callback)(void));
extern s32 script_actor_step(FadeWipeTaskOwner *owner);
extern void actor_script_state_free(FadeWipeTaskOwner *owner);
extern void fade_wipe_callback0_stub(void);
extern void fade_wipe_callback13_stub(void);
extern FadeWipeTaskNode *task_create_payload_after_parent(void *allocator, void *callback, s32 size);

void fade_wipe_task(FadeWipeTaskTask *task) {
    FadeWipeTaskOwner *owner;
    FadeWipeTaskData *data;
    FadeWipeTaskNode *node;
    s32 state;

    owner = task->owner_24;
    data = owner->data_25C;

    if ((task->flags_18 & 0x20) != 0) {
        task->state_19 = 0xFF;
    }

    state = task->state_19;
    if (state == 4) {
        return;
    }
    if (state < 4) {
        if (state == 1) {
            goto state_1;
        }
        if (state >= 1) {
            goto state_2_dispatch;
        }
        if (state >= 0) {
            goto state_0;
        }
        goto done;

state_2_dispatch:
        if (state >= 3) {
            goto done;
        }
        goto state_2;
    } else {
        if (state == 0xFF) {
            goto state_ff;
        }
        if (state >= 0xFF) {
            return;
        }
        return;
    }

state_0:
        task->timer_1B = 0xFA;
        owner->byte_26C = 1;
        data = arena_allocate_counted_list0(1, 0x98);
        memset(data, 0, 0x98);
        owner->data_25C = data;
        owner->byte_1FA = 0;
        actor_script_state_create(task);
        script_handler_install(owner, 0, fade_wipe_callback0_stub);
        script_handler_install(owner, 0x0D, fade_wipe_callback13_stub);
        owner->sub_1D8->field_1A0 = 0;
        task->state_19 = 1;
        goto done;
state_1:
        script_actor_step(owner);
        if (owner->byte_1FB == 1) {
            memset(data, 0, 0x98);
            owner->byte_1FB = 0;
        }
        goto done;
state_2:
        if (owner->byte_1FA == 1) {
            if (fade_wipe_build_params(owner, data) == 0) {
                goto done;
            }
            node = task_create_payload_after_parent(task_layer6, fade_wipe_draw_step, 0x28);
            if (node != 0) {
                fade_wipe_drawing = 1;
                node->data_24 = data;
            }
            owner->byte_1FA = 0;
        }
        script_actor_step(owner);
        goto done;
state_ff:
        if (owner->data_25C != 0) {
            arena_free_list0(owner->data_25C);
            owner->data_25C = 0;
        }
        actor_script_state_free(owner);
        task->flags_18 |= 0x40;
        fade_wipe_node = 0;
        fade_wipe_drawing = 0;
done:
    ;
}
