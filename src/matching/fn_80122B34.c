typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;

typedef struct ShipPadVibrationScriptTaskTask ShipPadVibrationScriptTaskTask;
typedef struct ShipPadVibrationScriptTaskOwner ShipPadVibrationScriptTaskOwner;
typedef struct ShipPadVibrationScriptTaskData ShipPadVibrationScriptTaskData;
typedef struct ShipPadVibrationScriptTaskNode ShipPadVibrationScriptTaskNode;
typedef struct ShipPadVibrationScriptTaskSub ShipPadVibrationScriptTaskSub;

struct ShipPadVibrationScriptTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 timer_1B;
    u8 pad_1C[0x24 - 0x1C];
    ShipPadVibrationScriptTaskOwner *owner_24;
};

typedef struct AnimationState { u8 pad0[10]; unsigned short count; } AnimationState;
struct ShipPadVibrationScriptTaskData {
    void *handle;
    void *entries;
    AnimationState *state;
    ShipPadVibrationScriptTaskTask *task;
};
typedef struct Script { u8 pad0[0x24]; void *handle; u8 entries[1]; } Script;
typedef struct ScriptOwner { u8 pad0[0x10]; Script *script; } ScriptOwner;

struct ShipPadVibrationScriptTaskNode {
    u8 pad_00[0x24];
    ShipPadVibrationScriptTaskData *data_24;
};

struct ShipPadVibrationScriptTaskSub {
    u8 pad_000[0x1A0];
    s32 field_1A0;
};

struct ShipPadVibrationScriptTaskOwner {
    u8 pad_000[0x1C8];
    ScriptOwner *script_owner;
    u8 pad_1CC[12];
    ShipPadVibrationScriptTaskSub *sub_1D8;
    u8 pad_1DC[0x1FA - 0x1DC];
    s8 byte_1FA;
    s8 byte_1FB;
    u8 pad_1FC[0x25C - 0x1FC];
    ShipPadVibrationScriptTaskData *data_25C;
    u8 pad_260[0x26C - 0x260];
    u8 byte_26C;
};

extern void *active_pad_index;

extern void *task_layer6;

extern ShipPadVibrationScriptTaskData *arena_allocate_counted_list0(s32 heap, s32 size);
extern void arena_free_list0(void *resource);
extern s32 fade_wipe_build_params(ShipPadVibrationScriptTaskOwner *owner, ShipPadVibrationScriptTaskData *data);
extern void fade_wipe_draw_step(ShipPadVibrationScriptTaskNode *node);
extern void actor_script_state_create(ShipPadVibrationScriptTaskTask *task);
extern void script_handler_install(ShipPadVibrationScriptTaskOwner *owner, s32 id, void (*callback)(void));
extern s32 script_actor_step(ShipPadVibrationScriptTaskOwner *owner);
extern void actor_script_state_free(ShipPadVibrationScriptTaskOwner *owner);
extern void ship_pad_vibration_callback_0_true(void);
extern void ship_pad_vibration_callback_13_true(void);
extern void *ship_pad_vibration_pattern_start(void *, ShipPadVibrationScriptTaskData *);
extern ShipPadVibrationScriptTaskNode *task_create_payload_after_parent(void *allocator, void *callback, s32 size);

void ship_pad_vibration_script_task(ShipPadVibrationScriptTaskTask *task) {
    ShipPadVibrationScriptTaskOwner *owner;
    ShipPadVibrationScriptTaskData *data;
    ShipPadVibrationScriptTaskNode *node;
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
        data = arena_allocate_counted_list0(1, 0x10);
        memset(data, 0, 0x10);
        if ((data->state = (AnimationState *)arena_allocate_counted_list0(1, 0x98)) == 0) {
            if (data != 0) arena_free_list0(data);
            goto done;
        }
        owner->data_25C = data;
        data->task = task;
        owner->byte_1FA = 0;
        actor_script_state_create(task);
        script_handler_install(owner, 0, ship_pad_vibration_callback_0_true);
        script_handler_install(owner, 0x0D, ship_pad_vibration_callback_13_true);
        owner->sub_1D8->field_1A0 = 0;
        task->state_19 = 1;
        goto done;
state_1:
        script_actor_step(owner);
        if (owner->byte_1FB == 1) {
            owner->byte_1FB = 0;
        }
        goto done;
state_2:
        if (owner->byte_1FA == 1) {
            u8 *cursor = (u8 *)owner->script_owner->script;
            data->handle = ((Script *)cursor)->handle;
            cursor = ((Script *)cursor)->entries;
            data->entries = cursor;
            if ((s32)data->handle >= 100) data->handle = active_pad_index;
            ship_pad_vibration_pattern_start(task, data);
            owner->byte_1FA = 0;
        }
        if (script_actor_step(owner) == 0 && data->state->count == 0) {
            task->state_19 = 1;
            owner->byte_1FB = 1;
        }
        goto done;
state_ff:
        if (data->state != 0) {
            arena_free_list0(data->state);
            data->state = 0;
        }
        if (owner->data_25C != 0) {
            arena_free_list0(owner->data_25C);
            owner->data_25C = 0;
        }
        actor_script_state_free(owner);
        task->flags_18 |= 0x40;

done:
    ;
}
