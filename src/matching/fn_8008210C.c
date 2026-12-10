typedef signed char s8;

extern s8 acting_battle_slot;
extern int battle_slot_command_resource_byte(int value);

/* Calls battle_slot_command_resource_byte for the current slot acting_battle_slot and discards the
   result (battle_slot_command_resource_byte has no side effects). */
void battle_current_slot_command_resource_byte_discard(void) {
    battle_slot_command_resource_byte(acting_battle_slot);
}
