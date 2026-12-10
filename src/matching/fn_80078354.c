extern signed char enemy_moves[];

/* Reads the signed byte at +0x526 of 0x24-byte record `index` of
   enemy_moves: the command-kind-12 class lookup (as in battle_slot_command_resource_byte). */
int battle_resource_class_byte(int index) {
    return enemy_moves[index * 0x24 + 0x526];
}
