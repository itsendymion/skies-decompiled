typedef struct BattleAiAnyPartyStatus100000Record {
    char pad_0x0[0x1c];
    unsigned int flags_0x1c;
} BattleAiAnyPartyStatus100000Record;

extern BattleAiAnyPartyStatus100000Record *battle_members[];

int battle_slot_is_able(signed char index);

/* AI condition (ai_tests[57]): some present party slot has status
 * bit 0x100000.
 */
int battle_ai_any_party_status_100000(void) {
    int index;

    for (index = 0; index <= 3; index++) {
        if (battle_slot_is_able((signed char)index) != 0 && (battle_members[index]->flags_0x1c & 0x100000)) {
            return 1;
        }
    }

    return 0;
}
