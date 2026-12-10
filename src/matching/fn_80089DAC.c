typedef unsigned char u8;

extern u8 *battle_members[];

int battle_slot_is_able(signed char index);

int battle_ai_pick_enemy_lowest_hp(void)
{
    u8 **records;
    int index;
    int selected;
    int least = 99999;

    records = &battle_members[4];
    for (index = 4; index <= 0xB; index++, records++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            int value = *(int *)(*records + 0x14);

            if (least > value) {
                selected = index;
                least = value;
            }
        }
    }

    return selected;
}
