typedef signed short s16;

extern char battle_enemy_model_format[];
extern void fn_8025CB24(char *destination, const char *format, ...);

void battle_enemy_model_name_format(s16 kind, s16 alternate, s16 normal, char *destination) {
    switch (kind) {
    case 24:
    case 25:
    case 29:
    case 30:
        fn_8025CB24(destination, battle_enemy_model_format, alternate, kind);
        break;
    default:
        fn_8025CB24(destination, battle_enemy_model_format, normal, kind);
        break;
    }
}
