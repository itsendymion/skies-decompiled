typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShipPadVibrationPatternStepEntry {
    u8 unk0;
    u8 unk1;
    u16 duration;
} ShipPadVibrationPatternStepEntry;

typedef struct ShipPadVibrationPatternStepState {
    void *handle;
    u32 counter;
    u16 entry_index;
    u16 entry_count;
    u32 loop_count;
    u32 loop_limit;
    u8 unk14; /* rumble packet +0x14..+0x18 sent to rumble_apply_packet */
    u8 unk15;
    u8 active0; /* packet +2: rumble level (clamped to 7) */
    u8 active1;
    u8 unk18;
    u8 pad19[3];
    ShipPadVibrationPatternStepEntry entries[31]; /* zero duration = end sentinel */
} ShipPadVibrationPatternStepState;

typedef struct ShipPadVibrationPatternStepObj {
    u8 pad0[0x18];
    u8 flags18;
    u8 pad19[0xB];
    ShipPadVibrationPatternStepState *state;
} ShipPadVibrationPatternStepObj;

void rumble_apply_packet(void *handle, void *arg);
void rumble_stop_and_clear(void *handle);
void arena_free_list0(void *resource);

/* Per-frame step of a pad-vibration pattern task (created by ship_handle_sequence_task_create):
   re-sends the rumble packet, advances entries on duration boundaries, loops
   up to loop_limit times, then stops the motor and frees the state. */
void ship_pad_vibration_pattern_step(ShipPadVibrationPatternStepObj *obj) {
    ShipPadVibrationPatternStepState *state = obj->state;
    u32 counter;
    u32 duration;

    state->counter++;
    duration = state->entries[state->entry_index].duration + 1;
    counter = state->counter;

    if (counter % duration != 0) {
        rumble_apply_packet(state->handle, &state->unk14);
    } else {
        state->entry_index++;
        if (state->entries[state->entry_index].duration == 0) {
            state->loop_count++;
            if (state->loop_count >= state->loop_limit) {
                rumble_stop_and_clear(state->handle); /* stop the motor */
                if (obj->state != 0) {
                    arena_free_list0(obj->state);
                    obj->state = 0;
                }
                obj->flags18 |= 0x40;
                return;
            }
            state->entry_index = 0;
        }
        rumble_apply_packet(state->handle, &state->unk14);
        /* The packet above still carries the previous entry's bytes;
           the new entry takes effect on the next call. */
        state->counter = 0;
        state->active0 = state->entries[state->entry_index].unk0;
        state->active1 = state->entries[state->entry_index].unk1;
    }
}
