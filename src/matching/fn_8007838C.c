extern signed char magic_records[];

/* Reads the signed byte at +0x15 of 0x30-byte record `index` of
   magic_records: the party kind 1/2/8 class lookup (as in battle_slot_command_resource_byte). */
int battle_weapon_class_byte(int index) {
    return magic_records[index * 0x30 + 0x15];
}
