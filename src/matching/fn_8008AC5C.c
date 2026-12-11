typedef struct BattleAiAllPartyStatus80000Record {
    char pad_0x0[0x1c];
    unsigned int flags_0x1c;
} BattleAiAllPartyStatus80000Record;

extern BattleAiAllPartyStatus80000Record *battle_members[];

int battle_slot_is_able(signed char index);

/* AI condition (ai_tests[56]): every present party slot has status
 * bit 0x80000 (also true when none is present).
 */
int battle_ai_all_party_status_80000(void) {
    int index;

    for (index = 0; index <= 3; index++) {
        if (battle_slot_is_able((signed char)index) != 0 && !(battle_members[index]->flags_0x1c & 0x80000)) {
            return 0;
        }
    }

    return 1;
}
