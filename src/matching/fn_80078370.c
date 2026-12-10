extern signed char item_records[];

/* Reads the signed byte of 0x24-byte record `index` at
   item_records - 0x21AE: the command-kind-5 (item) class lookup
   (as in battle_slot_command_resource_byte). */
int battle_item_class_byte(int index) {
    return item_records[index * 0x24 - 0x21AE];
}
