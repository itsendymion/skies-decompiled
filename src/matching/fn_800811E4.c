typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleSlotPickIdleStateInner {
    u8 pad_00[0x4];
    u32 flags_04;
} BattleSlotPickIdleStateInner;

typedef struct BattleSlotPickIdleStateObject {
    u8 pad_00[0x24];
    BattleSlotPickIdleStateInner *inner_24;
} BattleSlotPickIdleStateObject;

typedef struct BattleSlotPickIdleStateData {
    u8 pad_00[0x1C];
    u32 flags_1C;
} BattleSlotPickIdleStateData;

typedef struct BattleSlotPickIdleStateSlot {
    s32 state_00;
    u8 pad_04[0x5];
    u8 byte_09;
    u8 pad_0A[0x6];
} BattleSlotPickIdleStateSlot;

extern BattleSlotPickIdleStateObject *battle_piece_tasks[12];
extern BattleSlotPickIdleStateSlot battle_slots[12];
extern BattleSlotPickIdleStateData *battle_members[12];
extern u16 battle_slot_wait_counters[12];

/* A pending flag (inner +4 bit 0x20) forces the slot into state 0x12 once. */
static inline void consume_pending_reset(s16 index)
{
    if (battle_piece_tasks[index]->inner_24->flags_04 & 0x20) {
        battle_piece_tasks[index]->inner_24->flags_04 &= 0xFFFFFFDF;
        battle_slots[index].state_00 = 0x12;
    }
}

static inline void enter_state(s16 index, s32 state)
{
    battle_slots[index].state_00 = state;
    battle_slots[index].byte_09 = 0;
    battle_slot_wait_counters[index] = 0;
}

/* Selects the slot's idle state from mode: 0/1 -> state 0, 2/3 -> state 2,
   plus one when data flag 0x8000 is set. Moving between states of the same
   parity only rewrites the state; anything else restarts it through enter_state.
   A mode outside 0..3 leaves `state` unassigned (retail reads the stale r3). */
void battle_slot_pick_idle_state(s16 index, s32 mode)
{
    s32 alternate = 0;
    s32 state;

    if (battle_piece_tasks[index] == 0) {
        return;
    }
    consume_pending_reset(index);
    if (battle_members[index]->flags_1C & 0x8000) {
        alternate = 1;
    }
    switch (mode) {
    case 0:
    case 1:
        state = alternate != 0;
        break;
    case 2:
    case 3:
        state = 2;
        if (alternate) {
            state = 3;
        }
        break;
    }
    switch (battle_slots[index].state_00) {
    case 0:
    case 2:
        if (state == 0 || state == 2) {
            battle_slots[index].state_00 = state;
            return;
        }
        break;
    case 1:
    case 3:
        if (state == 1 || state == 3) {
            battle_slots[index].state_00 = state;
            return;
        }
        break;
    }
    consume_pending_reset(index);
    if (state != battle_slots[index].state_00) {
        enter_state(index, state);
    }
}
