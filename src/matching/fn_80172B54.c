typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;

typedef struct CardScreenFillSkillTablePair {
    s32 first;
    s32 second;
} CardScreenFillSkillTablePair;

extern u8 menu_screen_table[];

extern int flag_40f_test(s8 selector);
extern int flag_425_test(s8 selector);
extern void field_menu_store_table_cell(CardScreenFillSkillTablePair *base, s32 row, s32 column, s32 value);
extern void skill_table_copy_pairs(void *state, CardScreenFillSkillTablePair *source);

void card_screen_fill_skill_table(void)
{
    CardScreenFillSkillTablePair table[11];
    void *state;
    s32 row;
    s32 column;
    s32 selector;

    state = *(void **)(*(u8 **)(menu_screen_table + 0x218) + 0x24);
    state = *(void **)((u8 *)state + 0xBC);

    for (row = 0; row < 11; row++) {
        for (column = 0; column < 2; column++) {
            field_menu_store_table_cell(table, row, column, -1);
        }
    }

    for (row = 0; row < 11; row++) {
        for (column = 0; column < 2; column++) {
            selector = row * 2 + column;
            if (flag_40f_test((s8)selector) != 0) {
                if (flag_425_test((s8)selector) != 0) {
                    field_menu_store_table_cell(table, row, 0, selector);
                } else {
                    field_menu_store_table_cell(table, row, 1, selector);
                }
            } else {
                field_menu_store_table_cell(table, row, column, -1);
            }
        }
    }

    skill_table_copy_pairs(state, table);
}
