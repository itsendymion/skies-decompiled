typedef signed char s8;
typedef unsigned char u8;

extern u8 game_progress[];
extern int party_member_has_learned(void *record, s8 selector);

int party_member_knows_any_spell(int recordIndex) {
    int selector;
    u8 *record = game_progress + recordIndex * 0x5c;

    for (selector = 0; selector < 0x24; selector++) {
        if (party_member_has_learned(record, (s8)selector) != 0) {
            return 1;
        }
    }
    return 0;
}
