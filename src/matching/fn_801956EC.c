typedef signed char s8;
typedef unsigned char u8;

extern u8 game_progress[];
extern int party_member_has_learned(void *, s8);

static inline int RecordHasSelector(int recordIndex)
{
    int selector;
    u8 *record = game_progress + recordIndex * 0x5C;

    for (selector = 0; selector < 36; selector++) {
        if (party_member_has_learned(record, (s8)selector) != 0) {
            return 1;
        }
    }
    return 0;
}

int character_screen_magic_row_state(int recordIndex)
{
    if (RecordHasSelector(recordIndex) == 1) {
        return 15;
    }
    return 13;
}
