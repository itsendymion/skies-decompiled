extern int battle_slot_is_able(signed char index);

int battle_ai_party_numbers_three(void) {
    int index;
    int count = 0;

    for (index = 0; index <= 3; index++) {
        if (battle_slot_is_able(index) != 0) {
            count++;
        }
    }

    return !(3 - count);
}
