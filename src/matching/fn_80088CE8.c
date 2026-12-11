typedef signed char s8;
typedef unsigned char u8;

typedef struct BattleAiPickPartyForcedOrRandomEntry {
    int state_00;
    s8 forced_04;
    u8 pad_05[0x20 - 0x05];
} BattleAiPickPartyForcedOrRandomEntry;

typedef struct SlotState { u8 pad_00[0x1C]; unsigned int flags_1C; } SlotState;
extern SlotState *battle_members[];
extern int ai_target_candidates[];
extern BattleAiPickPartyForcedOrRandomEntry battle_command_records[];

int battle_slot_is_able(signed char index);
int game_rand(void);

static inline int PickAnySlot(void)
{
    int index;
    int count = 0;

    ai_target_candidates[0] = -1;

    for (index = 1; index <= 3; index++) {
        ai_target_candidates[index] = -1;
    }

    for (index = 0; index <= 3; index++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            ai_target_candidates[count] = index;
            count++;
        }
    }

    return ai_target_candidates[game_rand() % count];
}

int battle_ai_pick_party_forced_or_random(int slot)
{
    int index;
    int count = 0;
    int result;

    for (index = 0; index <= 3; index++) {
        ai_target_candidates[index] = -1;
    }

    for (index = 0; index <= 3; index++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            if ((battle_members[index]->flags_1C & 0x4000) == 0) {
                ai_target_candidates[count] = index;
                count++;
            }
        }
    }

    if (count != 0) {
        if (battle_command_records[slot].forced_04 > 3) {
            result = ai_target_candidates[game_rand() % count];
        } else {
            return battle_command_records[slot].forced_04;
        }
    } else {
        battle_command_records[slot].state_00 = 0x226;
        result = PickAnySlot();
    }
    return result;
}
