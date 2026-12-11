typedef signed char s8;
typedef int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShipPadVibrationPatternStartEntry {
    u8 unk0;
    u8 unk1;
    u16 duration;
} ShipPadVibrationPatternStartEntry;

typedef struct ShipPadVibrationPatternStartState {
    void *handle;
    u32 counter;
    u16 entry_index;
    u16 entry_count;
    s32 loop_count;
    s32 loop_limit;
    u8 unk14;
    u8 unk15;
    u8 active0;
    u8 active1;
    u8 unk18;
    u8 pad19[3];
    ShipPadVibrationPatternStartEntry entries[31];
} ShipPadVibrationPatternStartState;

typedef struct ShipPadVibrationPatternStartSourceEntry {
    u32 unk0;
    u32 unk1;
    u32 duration;
} ShipPadVibrationPatternStartSourceEntry;

typedef struct ShipPadVibrationPatternStartInit {
    void *handle;
    ShipPadVibrationPatternStartSourceEntry *entries;
    ShipPadVibrationPatternStartState *state;
} ShipPadVibrationPatternStartInit;

typedef struct ShipPadVibrationPatternStartObj {
    u8 pad0[0x24];
    ShipPadVibrationPatternStartInit *init;
    ShipPadVibrationPatternStartState *state;
} ShipPadVibrationPatternStartObj;

extern void *task_layer6;

s32 rumble_channel_available(void *handle);
void *task_create_payload_after_parent(void *allocator, void *callback, s32 size);
void ship_pad_vibration_task_step(void);

/* Starts a pad-vibration pattern for the PadVibration handler (ship_pad_vibration_script_task):
   creates a task stepped by ship_pad_vibration_task_step and copies up to 31 script entries
   into the caller-provided 0x98-byte state. Returns 0 if the channel has no
   rumble or allocation fails. */
ShipPadVibrationPatternStartObj *ship_pad_vibration_pattern_start(void *unused, ShipPadVibrationPatternStartInit *init) {
    ShipPadVibrationPatternStartObj *obj;
    s32 i;
    ShipPadVibrationPatternStartSourceEntry *src;
    ShipPadVibrationPatternStartState *state;
    ShipPadVibrationPatternStartEntry *dst;

    if (rumble_channel_available(init->handle) == 0) { /* rumble not available */
        return 0;
    }

    obj = task_create_payload_after_parent(task_layer6, ship_pad_vibration_task_step, 8);
    if (obj == 0) {
        return 0;
    }

    obj->init = init;
    i = 0;
    obj->state = init->state;
    state = init->state;
    src = init->entries;
    dst = state->entries;

    state->handle = init->handle;
    state->entry_index = 0;
    state->loop_count = 0;
    state->counter = 0;

    for (; i < 31; i++) {
        dst->unk0 = src->unk0;
        dst->unk1 = src->unk1;
        dst->duration = src->duration;
        src++;
        if (dst->duration == 0) {
            state->entry_count = i + 1;
            state->loop_limit = (s8)dst->unk1;
            break;
        }
        dst++;
    }

    if (i >= 31) { /* no sentinel: truncate into the last slot */
        dst[-1].duration = 0;
        state->entry_count = 31;
        state->loop_limit = (s8)dst[-1].unk1;
    }

    /* Initial packet: first entry's level and second byte. */
    state->unk14 = 1;
    state->unk15 = 0;
    state->unk18 = 0;
    state->active0 = state->entries[0].unk0;
    state->active1 = state->entries[0].unk1;

    return obj;
}
