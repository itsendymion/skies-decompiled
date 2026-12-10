typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

extern u8 menu_screen_table[];
extern u8 game_progress[];

extern int field_menu_ship_target_available(void);
/* field_menu_ship_max_hp is defined void but leaves the ship's maximum HP (the
   ship_stats_maximum_hp result) in r3. */
extern int field_menu_ship_max_hp(void);

int item_use_target_hp_below_max(s8 index) {
    if (index < 4) {
        s8 *indices = *(s8 **)(menu_screen_table + 0);
        s8 record_index = indices[index];
        u8 *record = game_progress + record_index * 0x5C;

        return *(s16 *)(record + 0x1A) > *(s16 *)(record + 0x18);
    }

    if (field_menu_ship_target_available() == 0) {
        return 0;
    }

    {
        u8 *ship = *(u8 **)(menu_screen_table + 4);

        /* Ship maximum HP above current HP (+0x14). */
        return field_menu_ship_max_hp() > *(int *)(ship + 0x14);
    }
}
