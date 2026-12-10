extern int battle_character_find_by_id(int value);

/* Returns whether an object exists for the signed-byte state index. */
int battle_character_exists_s8(signed char value) {
    return battle_character_find_by_id(value) != 0;
}
