extern unsigned char lbl_803482C8;
extern void battle_character_action_archive_name(void* first, void* second, void* third, void* output);
extern void battle_path_join_and_validate(void* state, void* value);

/* Formats the object's .MLK name (battle_character_action_archive_name) and checks "/BEFF/" + name
   via battle_path_join_and_validate. Retail leaves file_exists_on_disc's existence result in r3, which
   battle_action_collect_candidates reads as this function's return value. */
void battle_character_action_archive_exists(void* first, void* second, void* third) {
    unsigned int value[4];
    battle_character_action_archive_name(first, second, third, value);
    /* lbl_803482C8: "/BEFF/" */
    battle_path_join_and_validate(&lbl_803482C8, value);
}
