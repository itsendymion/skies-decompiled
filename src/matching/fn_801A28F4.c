typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    s32 slots[2];
} StateSlots;

typedef struct {
    void *slots[2];
} ResourceSlots;

typedef struct MemoryCardPollBothSlotsSlotState {
    s32 *status_slot;
    s32 *state_slot;
    void **resource_slot;
} MemoryCardPollBothSlotsSlotState;

extern StateSlots card_poll_states;
extern u32 card_poll_mask;
extern ResourceSlots card_work_areas;

extern void reset_button_track(void);
extern void *arena_allocate_tracked(s32 size);
extern void arena_free_list0_clone(void *resource);
extern s32 memory_card_has_skies_save(s32 index);
extern s32 memory_card_map_status(s32 value);
extern s32 fn_80245960(s32 index);
extern s32 fn_80245990(s32 index, s32 *out0, s32 *out1);
extern s32 fn_802480AC(s32 index, s32 *out, s32 arg2);
extern s32 fn_80248708(s32 index, s32 *out0, s32 *out1);
extern void fn_80248DCC(s32 index, void *resource, void (*callback)(void), s32 arg3);
extern s32 fn_80249008(s32 index);
extern void memory_card_slot1_detached(void);
extern void memory_card_slot0_detached(void);

static inline s32 choose_status(const s32 *status, s32 *selected)
{
    s32 result = status[0];
    s32 other;
    *selected = 0;
    if (result == 0 || (other = status[1]) == 0)
        return 0;
    if (result == 4) {
        if (other != 1) {
            *selected = 1;
            result = other;
        } else {
            return result;
        }
    } else if (other == 4) {
        switch (result) {
        case 1:
            *selected = 1;
            result = other;
            break;
        default:
            break;
        }
    } else {
        switch (result) {
        case 1:
            if (other != 1) {
                *selected = 1;
                result = other;
            }
            break;
        default:
            break;
        }
    }
    return result;
}

s32 memory_card_poll_both_slots(s32 *out_changed)
{
    s32 poll0;
    s32 poll1;
    s32 out0;
    s32 wait_value;
    s32 out1;
    s32 ret;
    s32 status[2];
    u32 mask;
    s32 index;
    u32 pending_mask;
    MemoryCardPollBothSlotsSlotState slots;

    pending_mask = 0;
    index = 0;
    slots.status_slot = &status[0];
    slots.state_slot = &card_poll_states.slots[0];
    slots.resource_slot = &card_work_areas.slots[0];

    while (index < 2) {
        s32 result;

        mask = 1U << index;
        *slots.status_slot = 0;
        reset_button_track();
        do {
            result = fn_80248708(index, &poll0, &poll1);
        } while (result == -1);

        if (result != 0) {
            switch (result) {
            case -3:
                *slots.status_slot = 1;
                card_poll_mask &= ~mask;
                break;
            case -2:
                *slots.status_slot = 5;
                card_poll_mask |= mask;
                break;
            default:
                *slots.status_slot = *slots.state_slot;
                break;
            }
        } else if ((card_poll_mask & mask) != 0) {
            *slots.status_slot = *slots.state_slot;
        } else {
            *slots.resource_slot = arena_allocate_tracked(0xA000);
            fn_80248DCC(index, *slots.resource_slot, index == 0 ? memory_card_slot0_detached : memory_card_slot1_detached, 0);

            do {
                reset_button_track();
                result = fn_80245960(index);
            } while (result == -1);

            if (result == 0) {
                pending_mask |= mask;
            } else if (result == -6 || result == -13) {
                pending_mask |= mask;
                *slots.status_slot = 2;
            } else {
                *slots.status_slot = memory_card_map_status(result);
            }

            if (result == 0 || result == -6) {
                fn_802480AC(index, &out0, 0);
                do {
                    reset_button_track();
                    result = fn_80245960(index);
                } while (result == -1);

                if (out0 != 0 && result == 0) {
                    *slots.status_slot = 0;
                }
                if (result != 0) {
                    *slots.status_slot = memory_card_map_status(result);
                } else {
                    s32 frames;

                    do {
                        result = fn_80245990(index, &out1, &wait_value);
                    } while (result == -1);

                    if (result == 0) {
                        if (wait_value <= 0) {
                            frames = 0;
                        } else {
                            frames = out1 / 0x6000;
                            if (frames > 7) {
                                frames = 7;
                            }
                        }
                    } else {
                        frames = 0;
                    }

                    result = memory_card_has_skies_save(index);
                    if (frames == 0) {
                        if (result != 0) {
                            *slots.status_slot = 7;
                        } else {
                            *slots.status_slot = 6;
                        }
                    }
                }
            }

            if ((pending_mask & mask) != 0) {
                reset_button_track();
                fn_80249008(index);
            }
            arena_free_list0_clone(*slots.resource_slot);
            *slots.resource_slot = 0;
            *slots.state_slot = *slots.status_slot;
            card_poll_mask |= mask;
        }

        index++;
        slots.status_slot++;
        slots.state_slot++;
        slots.resource_slot++;
    }

    ret = choose_status(status, out_changed);

    card_poll_states.slots[0] = status[0];
    card_poll_states.slots[1] = status[1];
    return ret;
}
