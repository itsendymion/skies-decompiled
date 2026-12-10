typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

extern u8 game_progress[];
extern const u8 ship_templates[];
extern int game_rand(void);

int ship_roll_table_percentage(s8 *arg0, int index) {
    int threshold;
    int value;

    value = game_rand() % 100;
    if (arg0[1] == 0) {
        u8 *entry = game_progress;

        entry += arg0[3] * 0x5C;
        threshold = *(s16 *)(entry + 0x40);
    } else {
        const u8 *entry = ship_templates;

        entry += arg0[3] * 0x78;
        threshold = *(const s16 *)(entry + 0x20);
    }

    if (value <= threshold) {
        arg0[7] = 2;
        return 1;
    }
    return 0;
}
