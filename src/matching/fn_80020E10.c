extern char battle_character_name_strings[];

extern int fn_8025EF88(const char *left, const char *right);

int battle_name_classify_six_pairs(const char *value) {
    char *table = battle_character_name_strings;

    if (fn_8025EF88(value, table + 0x30) == 0 ||
        fn_8025EF88(value, table + 0x3C) == 0) {
        return 0;
    }

    if (fn_8025EF88(value, table + 0x48) == 0 ||
        fn_8025EF88(value, table + 0x54) == 0) {
        return 1;
    }

    if (fn_8025EF88(value, table + 0x60) == 0 ||
        fn_8025EF88(value, table + 0x6C) == 0) {
        return 2;
    }

    if (fn_8025EF88(value, table + 0x78) == 0 ||
        fn_8025EF88(value, table + 0x84) == 0) {
        return 3;
    }

    if (fn_8025EF88(value, table + 0x90) == 0 ||
        fn_8025EF88(value, table + 0x9C) == 0) {
        return 4;
    }

    if (fn_8025EF88(value, table + 0xA8) == 0 ||
        fn_8025EF88(value, table + 0xB4) == 0) {
        return 5;
    }

    return -1;
}
