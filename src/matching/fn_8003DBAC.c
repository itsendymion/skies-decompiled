typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleResourceIdFormatNameDigits {
    s8 digits[4];
} BattleResourceIdFormatNameDigits;

extern BattleResourceIdFormatNameDigits battle_resource_id_digits;
extern const char battle_resource_name_format[];
extern const char battle_resource_id_format[];

extern s32 fn_8025CB24(char *destination, const char *format, ...);

s32 battle_resource_id_format_name(s32 value, char *destination) {
    BattleResourceIdFormatNameDigits table = battle_resource_id_digits;

    if (value == 9999999) {
        return 0;
    }
    if (value >= 10000000) {
        s16 index;

        value -= 10000000;
        index = value / 1000;
        value = (s16)(value % 1000);

        if (index >= 3) {
            index = 0;
        }
        fn_8025CB24(destination, battle_resource_name_format, table.digits[index], value);
    } else {
        s16 millions = value / 100000;
        s16 hundreds;
        s16 ones;

        value = (s16)(value % 100000);
        hundreds = value / 100;
        ones = value % 100;
        fn_8025CB24(destination, battle_resource_id_format, millions, hundreds, ones);
    }
    return 1;
}
