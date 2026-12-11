typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct BattleAvailabilityBitClearIfInactiveState {
    u8 pad0[0xf4];
    u32 flags;
} BattleAvailabilityBitClearIfInactiveState;

extern BattleAvailabilityBitClearIfInactiveState battle_state;
extern s16 battle_slot_wait_bits;

void battle_availability_bit_clear_if_inactive(int index) {
    if (!(battle_state.flags & (1U << (s16)index))) {
        battle_slot_wait_bits &= ~(1U << (s16)index);
    }
}
