typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleMenuReadinessScoreRecord {
    u8 unused_00[0x1C];
    u32 flags_1C;
} BattleMenuReadinessScoreRecord;

extern u8 event_flag_bits[];
extern u8 game_progress[];
extern s32 battle_turn_slot;
extern s16 *party_spirit;
extern BattleMenuReadinessScoreRecord *battle_members[];

extern s32 battle_slot_is_able(s8 index);
extern s32 flags_count_set_of_22(void);

s32 battle_menu_readiness_score(void) {
    s32 result = 0;
    s32 index;

    if ((*(u32 *)(event_flag_bits + 0x24) & 0x10000000) != 0) {
        if ((s8)game_progress[battle_turn_slot + 0x328] == 0) {
            if (party_spirit[3] == party_spirit[4]) {
                for (index = 0; index <= 3; index++) {
                    if (battle_slot_is_able(index) == 0) {
                        goto done;
                    }
                    if ((battle_members[index]->flags_1C & 0x6D00) != 0) {
                        goto done;
                    }
                }

                if (*(s16 *)(game_progress + 0x348) >= 100) {
                    result = 2;
                }

            done:
                if ((u32)flags_count_set_of_22() != 0) {
                    result += 3;
                }
            }
        }
    }

    return result;
}
