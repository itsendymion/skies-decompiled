typedef unsigned int u32;

typedef struct BattleSlotStateChangeInner {
    char pad_0[4];
    u32 flags;
} BattleSlotStateChangeInner;

typedef struct BattleSlotStateChangeOuter {
    char pad_0[0x24];
    BattleSlotStateChangeInner* inner;
} BattleSlotStateChangeOuter;

extern BattleSlotStateChangeOuter* battle_piece_tasks[];
extern int battle_slots[];
extern unsigned short battle_slot_wait_counters[];

/* Changes the slot state of battle_slots[index] to `value`, restarting
   byte +9 and counter battle_slot_wait_counters only when the state changes. A pending
   reaction flag (0x20) is consumed first and forces state 0x12. */
void battle_slot_state_change(int index, int value) {
    int slot = (short)index;
    BattleSlotStateChangeInner* inner = battle_piece_tasks[slot]->inner;

    if (inner->flags & 0x20) {
        /* flags & ~0x20. */
        inner->flags = __rlwinm(inner->flags, 0, 27, 25);
        battle_slots[slot * 4] = 0x12;
    }

    if (value != battle_slots[slot * 4]) {
        battle_slots[slot * 4] = value;
        ((unsigned char*)battle_slots)[slot * 16 + 9] = 0;
        battle_slot_wait_counters[slot] = 0;
    }
}
