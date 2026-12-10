extern int battle_character_find_by_id(signed char value);

/* Returns whether an object exists for the state index (truncated to s8). */
int battle_character_exists(int value) {
    return battle_character_find_by_id((signed char)value) != 0;
}
