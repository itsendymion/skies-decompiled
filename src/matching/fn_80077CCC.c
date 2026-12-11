typedef struct BattlePartyAnyFlaggedForTargetRecord {
    char pad_00[0x1C];
    unsigned int flags_1C;
} BattlePartyAnyFlaggedForTargetRecord;

extern BattlePartyAnyFlaggedForTargetRecord *battle_members[];
extern int battle_slot_is_able(signed char index);

int battle_party_any_flagged_for_target(void) {
    int index;

    for (index = 0; index <= 3; index++) {
        if (battle_slot_is_able((signed char)index) != 0 &&
            (battle_members[index]->flags_1C & 0x10000)) {
            return 1;
        }
    }
    return 0;
}
