typedef signed short s16;

typedef struct Record {
    char pad_00[0x2C];
    s16 state_2C;
    char pad_2E[0x10];
} Record;

extern Record *ship_battle_table;
extern void ship_side_entry_list_build(int index, int mode);

void ship_record_select_binary_mode(int index, int reverse) {
    if (reverse == 0) {
        if (ship_battle_table[index].state_2C == 1) {
            ship_side_entry_list_build(index, 0);
        } else {
            ship_side_entry_list_build(index, 1);
        }
    } else {
        if (ship_battle_table[index].state_2C == 1) {
            ship_side_entry_list_build(index, 1);
        } else {
            ship_side_entry_list_build(index, 0);
        }
    }
}
