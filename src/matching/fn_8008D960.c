typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;

typedef struct Fn8008D960WorkEntry {
    s8 index;
    char pad_01[3];
    s32 value;
    char pad_08[4];
} Fn8008D960WorkEntry;

typedef struct Fn8008D960Inner {
    char pad_00[0xAE];
    s16 flags_AE;
} Fn8008D960Inner;

typedef struct Fn8008D960State {
    s16 index_00;
    s16 mode_02;
    char pad_04[4];
    Fn8008D960Inner *inner_08;
    char pad_0C[0x44];
    s8 phase_50;
} Fn8008D960State;

typedef struct Fn8008D960Object {
    void (*callback_00)(void);
    char pad_04[0x15];
    u8 slot_state_19;
    char pad_1A[0x0A];
    Fn8008D960State *state_24;
} Fn8008D960Object;

typedef struct Fn8008D960Slot {
    char pad_00[0x0D];
    s8 value_0D;
    char pad_0E[2];
} Fn8008D960Slot;

typedef struct Fn8008D960WorkTable {
    Fn8008D960WorkEntry entries[12];
} Fn8008D960WorkTable;

extern Fn8008D960Object *battle_piece_tasks[];
extern Fn8008D960WorkTable battle_ai_candidates;
extern Fn8008D960Slot battle_slots[];
extern s8 acting_battle_slot;

extern void battle_slot_task_two_state_step(void);
extern void battle_slot_task_interaction(void);
extern void battle_piece_task_mode_gate(void);
extern void battle_slot_task_paired_action(void);
extern void battle_board_collect_candidates(int index, Fn8008D960WorkEntry *entries, int flags);
extern s32 battle_target_is_selectable(s32 value);
extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern s32 battle_target_validity_for_actor(s16 index);

/* Resets the shared 12-entry ranking table and lets battle_board_collect_candidates rank it;
 * same helper shape as accepted battle_piece_task_pick_move_cell (inlined in retail). */
static inline Fn8008D960WorkEntry *prepare_candidates(s16 index)
{
    Fn8008D960WorkEntry *entries;
    s32 count;

    entries = battle_ai_candidates.entries;
    for (count = 0; count < 12; count++) {
        entries[count].value = 127;
        entries[count].index = -1;
    }
    battle_board_collect_candidates(index, entries, 3);
    return entries;
}

void battle_slot_candidate_step(Fn8008D960Object *object)
{
    s16 index;
    Fn8008D960WorkEntry *entry;
    s32 count;
    Fn8008D960State *state;
    Fn8008D960Inner *inner;
    s32 value;

    state = object->state_24;
    inner = state->inner_08;
    index = state->index_00;
    switch (object->slot_state_19) {
    case 0:
        if ((inner->flags_AE & 0x40) == 0) {
            battle_piece_tasks[index]->callback_00 = battle_slot_task_two_state_step;
            battle_piece_tasks[index]->slot_state_19 = 0;
            break;
        }
        object->slot_state_19 = 1;
    case 1:
        state->phase_50 = 0;
        object->slot_state_19 = 2;
        entry = prepare_candidates(index);
        for (count = 0; count <= 11; count++, entry++) {
            if (entry->value != 1) {
                break;
            }
            value = entry->index;
            if (acting_battle_slot != value && battle_target_is_selectable(value) == 0) {
                battle_slots[index].value_0D = value;
                return;
            }
        }
        if (battle_slot_readiness_filter(index, 0) != 0) {
            if (inner->flags_AE & 0x400) {
                battle_slot_pick_idle_state(index, 2);
            } else {
                battle_slot_pick_idle_state(index, 0);
            }
        }
        break;
    case 2:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            s32 result = battle_target_validity_for_actor(index);

            if (result == 1) {
                battle_piece_tasks[index]->callback_00 = battle_slot_task_interaction;
                battle_piece_tasks[index]->slot_state_19 = 0;
            } else if (result == 2) {
                state->phase_50 = 3;
                battle_piece_tasks[index]->callback_00 = battle_piece_task_mode_gate;
                battle_piece_tasks[index]->slot_state_19 = 0;
            } else if (index <= 3 && state->mode_02 == 2) {
                battle_piece_tasks[index]->callback_00 = battle_slot_task_two_state_step;
                battle_piece_tasks[index]->slot_state_19 = 0;
            } else {
                battle_piece_tasks[index]->callback_00 = battle_slot_task_paired_action;
                battle_piece_tasks[index]->slot_state_19 = 0;
            }
        }
        break;
    }
}
