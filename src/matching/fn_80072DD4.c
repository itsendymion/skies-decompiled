typedef signed short s16;

extern char battle_enemy_model_format[];
extern void fn_8025CB24(char *destination, const char *format, ...);
extern void battle_resource_directory_prefix(void *arg0, void *arg1);
extern void battle_model_reference_fill(void *arg0, void *arg1, void *arg2, int arg3, int arg4);

int battle_enemy_model_resolve(s16 kind, s16 alternate, s16 normal, void *destination)
{
    char stack_28[0x20];
    char stack_08[0x20];

    switch (kind) {
    case 24:
    case 25:
    case 29:
    case 30:
        fn_8025CB24(stack_28, battle_enemy_model_format, alternate, kind);
        break;
    default:
        fn_8025CB24(stack_28, battle_enemy_model_format, normal, kind);
        break;
    }

    battle_resource_directory_prefix(stack_08, stack_28);
    battle_model_reference_fill(stack_08, stack_28, destination, 0, 1);
    return 1;
}
