extern void* battle_character_find_by_id_or_first(int index);

/* Returns bit 21 (0x00200000) of the state flags +0xEC of the object found
   by battle_character_find_by_id_or_first(index); the lookup result is not null-checked. */
int battle_object_test_state_bit21(signed char index) {
    unsigned char* first = battle_character_find_by_id_or_first(index);
    unsigned char* second = *(unsigned char**)(first + 0x24);
    unsigned char* third = *(unsigned char**)(second + 0x4C);
    unsigned int flags = *(unsigned int*)(third + 0xEC);
    return (flags >> 21) & 1;
}
