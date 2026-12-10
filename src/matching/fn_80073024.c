typedef signed char s8;

extern char battle_sample_bank_strings[];

extern int fn_8025CB24(char *destination, const char *format, ...);
extern void battle_registry_register_name(int *entries, const char *name, void *owner);
extern void battle_start_character_file_loader(void);

void battle_crew_resources_register(int *entries, s8 *values, s8 mode) {
    char *formats = battle_sample_bank_strings;
    char name[0x0C];

    *entries = -1;
    switch (mode) {
    case 0:
        while (values[0] >= 0) {
            fn_8025CB24(name, formats + 0x28, values[0] + 1);
            battle_registry_register_name(entries, name, 0);
            fn_8025CB24(name, formats + 0x34, values[0] + 1);
            battle_registry_register_name(entries, name, 0);
            fn_8025CB24(name, formats + 0x40, values[0] + 1);
            battle_registry_register_name(entries, name, 0);
            fn_8025CB24(name, formats + 0x4C, values[0] + 1);
            battle_registry_register_name(entries, name, 0);
            break;
        }
        break;
    default:
        fn_8025CB24(name, formats + 0x58, mode + 29);
        battle_registry_register_name(entries, name, 0);
    }
    battle_start_character_file_loader();
}
