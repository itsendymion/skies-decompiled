__declspec(section ".sdata2") extern char battle_cupil_name[];

extern void battle_cupil_model_name(char *name);
extern int fn_8025EF88(const char *left, const char *right);
extern void battle_parse_save_command_name(const char *name, void **result);

int battle_target_is_special_model(void *target)
{
    void *resolved;
    char name[0x28];

    battle_cupil_model_name(name);
    if (fn_8025EF88(name, battle_cupil_name) != 0) {
        battle_parse_save_command_name(name, &resolved);
        return target == resolved;
    }

    return 0;
}
