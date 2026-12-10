typedef signed char s8;

extern void battle_character_flag_attachment_tasks(void *object);
extern void *battle_character_tasks[];

void battle_character_remove_from_registry(void *object)
{
    s8 index;

    battle_character_flag_attachment_tasks(object);

    for (index = 0; index < 14; index++) {
        if (battle_character_tasks[index] == object) {
            s8 shift;

            battle_character_tasks[index] = 0;
            for (shift = index; shift < 11; shift++) {
                battle_character_tasks[shift] = battle_character_tasks[shift + 1];
            }
            if (index < 12) {
                battle_character_tasks[shift] = 0;
            }
        }
    }
}
