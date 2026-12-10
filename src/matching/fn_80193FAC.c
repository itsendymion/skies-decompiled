extern char game_progress[];

/* Returns the Cupil name buffer in the game-state block (+0x331). */
char *field_menu_cupil_name(void) {
    return game_progress + 0x331;
}
