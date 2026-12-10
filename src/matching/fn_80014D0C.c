extern signed short battle_slot_wait_bits;

/* Sets the four low bits (actor slots 0..3) of the actor mask battle_slot_wait_bits. */
void battle_actor_mask_set_low(void) {
    battle_slot_wait_bits = battle_slot_wait_bits | 0xf;
}
