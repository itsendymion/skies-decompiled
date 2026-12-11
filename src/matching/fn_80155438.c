typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct ShipRumbleSequenceStepEntry {
    u8 first;
    u8 second;
    u16 duration;
} ShipRumbleSequenceStepEntry;

typedef struct ShipRumbleSequenceStepPair {
    u32 first;
    u32 second;
} ShipRumbleSequenceStepPair;

typedef struct ShipRumbleSequenceStepState {
    void *handle;
    u32 counter;
    u16 entry_index;
    u16 entry_count;
    u32 loop_count;
    u32 loop_limit;
    u32 field14;
    u32 field18;
    u8 unk1C;
    u8 unk1D;
    u8 active0;
    u8 active1;
    u8 unk20;
    u8 pad21[3];
    ShipRumbleSequenceStepEntry entries[31];
    ShipRumbleSequenceStepPair pairs[31];
} ShipRumbleSequenceStepState;

typedef struct ShipRumbleSequenceStepObj {
    u8 pad0[0x18];
    u8 flags18;
    u8 pad19[0xB];
    ShipRumbleSequenceStepState *state;
} ShipRumbleSequenceStepObj;

typedef struct ShipRumbleSequenceStepGlobal {
    u32 field00;
    u16 field04;
    u16 field06;
    u32 field08;
    u16 field0C;
    u16 field0E;
    u8 pad10[4];
    ShipRumbleSequenceStepEntry entries[31];
    ShipRumbleSequenceStepPair pairs[31];
} ShipRumbleSequenceStepGlobal;

extern ShipRumbleSequenceStepGlobal *ship_combo_queue;

void ship_timed_queue_take_into_payload(ShipRumbleSequenceStepState *state);
void rumble_apply_packet(void *handle, void *arg);
void rumble_stop_and_clear(void *handle);
void arena_free_list0(void *resource);

void ship_rumble_sequence_step(ShipRumbleSequenceStepObj *obj) {
    ShipRumbleSequenceStepState *state = obj->state;
    u32 counter;
    u32 duration;
    s32 i;
    ShipRumbleSequenceStepEntry *entry;
    ShipRumbleSequenceStepPair *pair;

    ship_timed_queue_take_into_payload(state);
    state->field14 = state->pairs[state->entry_index].first;
    state->field18 = state->pairs[state->entry_index].second;
    state->counter++;
    duration = state->entries[state->entry_index].duration + 1;
    counter = state->counter;

    if (counter % duration != 0) {
        if (state->field14 != 0) {
            if (counter % state->field14 != 0) {
                state->entries[state->entry_index].first *= -1;
            }
        }
        if (state->field18 != 0) {
            u32 remainder = state->counter % state->field18;
            if (remainder < state->field18 / 2) {
                return;
            }
        }
        rumble_apply_packet(state->handle, &state->unk1C);
    } else {
        state->entry_index++;
        if (state->entries[state->entry_index].duration == 0) {
            state->loop_count++;
            if (state->loop_count >= state->loop_limit) {
                rumble_stop_and_clear(state->handle);
                if (obj->state != 0) {
                    arena_free_list0(obj->state);
                    obj->state = 0;
                }
                obj->flags18 |= 0x40;
                entry = ship_combo_queue->entries;
                pair = ship_combo_queue->pairs;
                for (i = 31; i != 0; i--) {
                    entry->first = 0;
                    entry->second = 0;
                    entry->duration = 0;
                    pair->first = 0;
                    pair->second = 0;
                    entry++;
                    pair++;
                }
                ship_combo_queue->field00 = 0;
                return;
            }
            state->entry_index = 0;
        }
        rumble_apply_packet(state->handle, &state->unk1C);
        state->counter = 0;
        state->active0 = state->entries[state->entry_index].first;
        state->active1 = state->entries[state->entry_index].second;
    }
}
