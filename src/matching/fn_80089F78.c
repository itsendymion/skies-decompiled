typedef unsigned char u8;

extern u8 *battle_members[];

int battle_slot_is_able(signed char index);

int battle_ai_pick_party_lowest_hp(void)
{
    int index;
    int selected;
    int least = 99999;

    for (index = 0; index <= 3; index++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            int value = *(int *)(battle_members[index] + 0x14);

            if (least > value) {
                selected = index;
                least = value;
            }
        }
    }

    return selected;
}
