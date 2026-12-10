typedef unsigned char u8;

extern u8 *battle_members[];

int battle_slot_is_able(signed char index);

int battle_ai_pick_enemy_highest_hp(void)
{
    u8 **records = &battle_members[4];
    int index;
    int selected;
    int greatest = 0;

    for (index = 4; index <= 0xB; index++, records++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            int value = *(int *)(*records + 0x14);

            if (greatest < value) {
                selected = index;
                greatest = value;
            }
        }
    }

    return selected;
}
