extern void *battle_character_tasks[];

/* Returns the first null slot of the 14-entry table battle_character_tasks, or 14
   when full (caller: battle_command_call_chara_task). */
int battle_table_first_null_slot(void) {
    int i;

    for (i = 0; (signed char)i < 14; i++) {
        if (battle_character_tasks[i] == 0) {
            return i;
        }
    }

    return i;
}
