extern int battle_secondary_render_flags;

/* Returns the secondary render mode word battle_secondary_render_flags (callers save,
   override and restore it). */
int battle_render_get_secondary_mode(void) {
    return battle_secondary_render_flags;
}
