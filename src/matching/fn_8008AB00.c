typedef struct Unk80309DE4 {
    short field_0x0;
} Unk80309DE4;

extern Unk80309DE4 *battle_members[];

int battle_slot_is_able(signed char index);

/* AI condition (ai_tests[59]): some present party slot (0-3) has a
 * positive s16 at record +0x00.
 */
int battle_ai_any_party_word0_positive(void) {
    int index;

    for (index = 0; index <= 3; index++) {
        if (battle_slot_is_able((signed char)index) != 0 && battle_members[index]->field_0x0 > 0) {
            return 1;
        }
    }

    return 0;
}
