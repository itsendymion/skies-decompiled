typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShipHandleSequenceTaskCreateEntry {
    u8 unk0;
    u8 unk1;
    u16 duration;
} ShipHandleSequenceTaskCreateEntry;

typedef struct ShipHandleSequenceTaskCreateSourceEntry {
    u32 unk0;
    u32 unk1;
    u32 duration;
} ShipHandleSequenceTaskCreateSourceEntry;

typedef struct ShipHandleSequenceTaskCreateState {
    s32 handle;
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
    ShipHandleSequenceTaskCreateEntry entries[31];
} ShipHandleSequenceTaskCreateState;

typedef struct ShipHandleSequenceTaskCreateObject {
    u8 pad0[0x18];
    u8 flags18;
    u8 pad19[0xB];
    ShipHandleSequenceTaskCreateState *state;
} ShipHandleSequenceTaskCreateObject;

extern void *task_layer6;

extern s32 rumble_channel_available(s32 handle);
extern ShipHandleSequenceTaskCreateObject *task_create_payload_after_parent(void *allocator, void *callback, s32 size);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void ship_pad_vibration_pattern_step(ShipHandleSequenceTaskCreateObject *object);

ShipHandleSequenceTaskCreateObject *ship_handle_sequence_task_create(s32 handle, ShipHandleSequenceTaskCreateSourceEntry *source) {
    ShipHandleSequenceTaskCreateObject *object;
    void *raw_state;
    s32 i;
    ShipHandleSequenceTaskCreateState *state;
    ShipHandleSequenceTaskCreateEntry *destination;

    if (rumble_channel_available(handle) == 0) {
        return 0;
    }

    object = task_create_payload_after_parent(task_layer6, ship_pad_vibration_pattern_step, 0x28);
    if (object == 0) {
        return 0;
    }

    raw_state = arena_allocate_counted_list0(1, 0x98);
    object->state = raw_state;
    if (raw_state == 0) {
        object->flags18 |= 0x40;
        return 0;
    }

    state = object->state;
    state->handle = handle;
    state->entry_index = 0;
    state->loop_count = 0;
    state->counter = 0;
    for (i = 0, destination = state->entries; i < 31; i++) {
        destination->unk0 = source->unk0;
        destination->unk1 = source->unk1;
        destination->duration = source->duration;
        if (destination->duration == 0) {
            state->loop_limit = (s8)destination->unk1;
            state->entry_count = i + 1;
            break;
        }
        destination++;
        source++;
    }

    if (i >= 31) {
        destination[-1].duration = 0;
        state->entry_count = 31;
        state->loop_limit = (s8)destination[-1].unk1;
    }

    state->unk14 = 1;
    state->unk15 = 0;
    state->unk18 = 0;
    state->active0 = state->entries[0].unk0;
    state->active1 = state->entries[0].unk1;

    return object;
}
