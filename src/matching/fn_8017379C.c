typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ConfirmScreenSetupSkillTablePair {
    s32 first;
    s32 second;
} ConfirmScreenSetupSkillTablePair;

typedef struct ConfirmScreenSetupSkillTableSelection {
    u8 pad_00[0x4];
    s32 index_04;
    u8 pad_08[0x4];
    u32 mask_0C;
    u8 pad_10[0x3C];
    s32 field_4C;
} ConfirmScreenSetupSkillTableSelection;

extern u8 menu_screen_table[];
extern u8 *field_menu_root;

extern int flag_40f_test(s8 selector);
extern int flag_425_test(s8 selector);
extern void field_menu_store_table_cell(ConfirmScreenSetupSkillTablePair *base, s32 row, s32 column, s32 value);
extern void skill_table_copy_pairs(void *state, ConfirmScreenSetupSkillTablePair *source);
extern void menu_record_set_five_flags(void *selection, s8 a, s8 b, s8 c, s8 d, s8 e);

void confirm_screen_setup_skill_table(void)
{
    ConfirmScreenSetupSkillTablePair table[11];
    ConfirmScreenSetupSkillTableSelection *selection;
    void *state;
    s32 row;
    s32 column;
    s32 selector;
    s32 bit;

    selection = **(ConfirmScreenSetupSkillTableSelection ***)(field_menu_root + 0x24);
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

    selection->mask_0C = *(u32 *)((u8 *)state + 0x58);
    for (bit = 0; bit < 32; bit++) {
        if (selection->mask_0C & (1 << bit)) {
            selection->index_04 = bit;
            break;
        }
    }
    selection->field_4C = 0;
    menu_record_set_five_flags(selection, 1, 0, 0, 0, 1);
}
