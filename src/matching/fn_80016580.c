typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleOpeningStatusTaskRecord {
    u8 pad_00[0x1C];
    u32 value_1C;
} BattleOpeningStatusTaskRecord;

typedef struct BattleOpeningStatusTaskObject {
    s8 index_00;
    u8 pad_01[0x43];
    u32 flags_44;
    u8 pad_48[0x08];
    u32 flags_50;
    u8 pad_54[0x188];
    void *resource_1DC;
} BattleOpeningStatusTaskObject;

typedef struct BattleOpeningStatusTaskMiddle {
    u8 pad_00[0x4C];
    BattleOpeningStatusTaskObject *object_4C;
} BattleOpeningStatusTaskMiddle;

typedef struct BattleOpeningStatusTaskRoot {
    u8 pad_00[0x24];
    BattleOpeningStatusTaskMiddle *middle_24;
} BattleOpeningStatusTaskRoot;

typedef struct BattleOpeningStatusTaskState {
    s16 timer_00;
    u8 pad_02[0x02];
    u32 flags_04;
} BattleOpeningStatusTaskState;

typedef struct BattleOpeningStatusTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleOpeningStatusTaskState *state_24;
} BattleOpeningStatusTaskTask;

typedef struct BattleOpeningStatusTaskGlobals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleOpeningStatusTaskGlobals;

extern BattleOpeningStatusTaskRecord *battle_members[];
extern BattleOpeningStatusTaskGlobals battle_state;
extern s16 battle_slot_wait_bits;
extern BattleOpeningStatusTaskRoot *battle_character_find_by_id(s32 index);
extern void battle_slot_group_reconcile_capabilities(u8 group);
extern s32 battle_slots_any_state_above_reference(s8 mode);
extern s32 battle_queue_end_of_turn_task(u32 mask, void *value, u8 group);
extern void battle_status_window_reset_forward(void);

void battle_opening_status_task(BattleOpeningStatusTaskTask *task)
{
    BattleOpeningStatusTaskState *state;
    BattleOpeningStatusTaskRoot *root;
    BattleOpeningStatusTaskObject *object;
    s32 index;

    state = task->state_24;
    battle_slot_wait_bits = battle_slot_wait_bits | 1;
    battle_slot_wait_bits = battle_slot_wait_bits | 2;
    battle_slot_wait_bits = battle_slot_wait_bits | 4;
    battle_slot_wait_bits = battle_slot_wait_bits | 8;

    switch (task->state_19) {
    case 0:
        task->state_19 = 0x14;
        break;
    case 20:
        if (battle_slots_any_state_above_reference(0) != 0) {
            battle_slot_group_reconcile_capabilities(0);
            state->timer_00 = 0x78;
        } else {
            state->timer_00 = 0;
        }
        task->state_19 = 0x15;
        break;
    case 21:
        if (state->timer_00 == 0) {
            if (battle_slots_any_state_above_reference(1) != 0) {
                battle_status_window_reset_forward();
                battle_slot_group_reconcile_capabilities(1);
                state->timer_00 = 0x78;
            }
            task->state_19 = 0x16;
        } else {
            state->timer_00--;
        }
        break;
    case 22:
        if (state->timer_00 == 0) {
            task->state_19 = 1;
        } else {
            state->timer_00--;
        }
        break;
    case 1:
        if (battle_queue_end_of_turn_task(0x40000, state, 0) != 0) {
            task->state_19 = 2;
            state->flags_04 |= 0x80000000;
        } else {
            task->state_19 = 3;
        }
        break;
    case 2:
        if ((state->flags_04 & 0x80000000) == 0) {
            task->state_19 = 3;
        }
        break;
    case 3:
        if (battle_queue_end_of_turn_task(0x80, state, 0) != 0) {
            task->state_19 = 4;
            state->flags_04 |= 0x80000000;
        } else {
            task->state_19 = 5;
        }
        break;
    case 4:
        if ((state->flags_04 & 0x80000000) == 0) {
            task->state_19 = 5;
        }
        break;
    case 5:
        if (battle_queue_end_of_turn_task(0x40000, state, 1) != 0) {
            task->state_19 = 6;
            state->flags_04 |= 0x80000000;
        } else {
            task->state_19 = 7;
        }
        break;
    case 6:
        if ((state->flags_04 & 0x80000000) == 0) {
            task->state_19 = 7;
        }
        break;
    case 7:
        if (battle_queue_end_of_turn_task(0x80, state, 1) != 0) {
            task->state_19 = 8;
            state->flags_04 |= 0x80000000;
        } else {
            task->state_19 = 9;
        }
        break;
    case 8:
        if ((state->flags_04 & 0x80000000) == 0) {
            task->state_19 = 9;
        }
        break;
    case 9:
        battle_slot_wait_bits &= ~1;
        battle_slot_wait_bits &= ~2;
        battle_slot_wait_bits &= ~4;
        battle_slot_wait_bits &= ~8;
        index = 0;
        while ((s8)index < 12) {
            root = battle_character_find_by_id(index);
            if (root != 0) {
                object = root->middle_24->object_4C;
                if ((object->flags_50 & 0x01000000) == 0) {
                    root = battle_character_find_by_id(index);
                    if (root != 0) {
                        object = root->middle_24->object_4C;
                        if (object->resource_1DC != 0) {
                            object->flags_44 = battle_members[object->index_00]->value_1C;
                        }
                    }
                }
            }
            index++;
        }
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        break;
    default:
        break;
    }
}
