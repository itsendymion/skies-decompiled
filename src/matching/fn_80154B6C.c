typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipCombinationQueueStepSlot {
    s32 active;
    s16 value;
    s16 timer;
} ShipCombinationQueueStepSlot;

typedef struct ShipCombinationQueueStepState {
    char pad_000[0x10];
    u32 count;
    char pad_014[0x174];
    ShipCombinationQueueStepSlot slots[10];
} ShipCombinationQueueStepState;

typedef struct ShipCombinationQueueStepGlobal {
    char pad_000[0x82C];
    s32 field_82c;
} ShipCombinationQueueStepGlobal;

extern ShipCombinationQueueStepState *ship_combo_queue;
extern ShipCombinationQueueStepGlobal field_script_state;

extern s32 rumble_default_channel(void);
extern s32 rumble_channel_available(s32 value);
extern void ship_combination_start(s32);

void ship_combination_queue_step(void) {
    ShipCombinationQueueStepState *state = ship_combo_queue;
    s32 i;
    ShipCombinationQueueStepSlot *slot;
    ShipCombinationQueueStepGlobal *global;

    if (state == 0) {
        return;
    }

    state->count = 0;
    slot = state->slots;
    global = &field_script_state;
    for (i = 0; i < 10; i++, slot++) {
        if (slot->active != 0) {
            slot->timer--;
            if (slot->timer < 0) {
                if (rumble_channel_available(rumble_default_channel()) != 0) {
                    ship_combination_start(slot->value);
                    if (global->field_82c != 0) {
                        global->field_82c = 4;
                    }
                }
                slot->active = 0;
                slot->value = 0;
                slot->timer = 0;
            }
        }
    }
}

void ship_combination_queue_add(s32 value, s32 timer) {
    ShipCombinationQueueStepState *state = ship_combo_queue;
    ShipCombinationQueueStepSlot *slot;
    s32 i;

    if (state == 0) {
        return;
    }

    slot = state->slots;
    for (i = 0; i < 10; i++, slot++) {
        if (slot->active == 0) {
            if (value >= 72) {
                value = 1;
            }
            if (value <= 0) {
                slot->active = 0;
                return;
            }
            slot->active = 1;
            slot->value = value;
            if (ship_combo_queue->count != 0) {
                slot->timer = ship_combo_queue->count + timer;
            } else {
                slot->timer = timer;
            }
            ship_combo_queue->count++;
            return;
        }
    }
}
