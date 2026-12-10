typedef signed short s16;
typedef signed int s32;

extern void *battle_character_tasks[];
extern void battle_actor_collect_flags(void *object, void *value);

void battle_actors_collect_flags_all(void) {
    s16 i;

    for (i = 0; i < 12; i++) {
        s32 value = 0;
        void *object = battle_character_tasks[i];

        if (object != 0) {
            battle_actor_collect_flags(object, &value);
        }
    }
}
