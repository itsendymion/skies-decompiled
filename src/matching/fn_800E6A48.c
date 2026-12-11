typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleResultsAwardExperienceStats {
    s8 job_00;
    u8 bonus_01;
    u8 pad_02[2];
    s32 exp_04;
    s32 next_08;
} BattleResultsAwardExperienceStats;

typedef struct BattleResultsAwardExperienceMember {
    u8 active_00;
    u8 pad_01[0x41];
} BattleResultsAwardExperienceMember;

typedef struct BattleResultsAwardExperienceStatus {
    u8 flag_00;
    u8 pad_01[0x6D];
} BattleResultsAwardExperienceStatus;

typedef struct BattleResultsAwardExperienceEvent {
    u8 pad_00[4];
    s16 kind_04;
    s16 value_06;
    s16 flags_08;
    s16 field_0A;
} BattleResultsAwardExperienceEvent;

typedef struct BattleResultsAwardExperienceState {
    u8 pad_00[4];
    s32 phase_04;
    u8 pad_08[4];
    s32 count_0C;
    s32 gain_10;
    u8 pad_14[0x20];
    s8 levels_34[4];
    u8 pad_38[0x18];
    BattleResultsAwardExperienceStats stats_50[4];
    u8 pad_80[0x140];
    BattleResultsAwardExperienceMember members_1C0[4];
    u8 pad_2C8[0xC08];
    BattleResultsAwardExperienceStatus status_ED0[4];
    u8 pad_1088[0x46A];
    s16 pending_14F2;
    u8 pad_14F4[0x44];
    BattleResultsAwardExperienceEvent events_1538[16];
} BattleResultsAwardExperienceState;

typedef struct BattleResultsAwardExperienceConfig {
    u8 pad_00[0x1C];
    s32 (*tables_1C)[99];
} BattleResultsAwardExperienceConfig;

extern BattleResultsAwardExperienceState *battle_results_state;
extern BattleResultsAwardExperienceConfig battle_result;

static inline void level_up(s32 i, s8 new_level)
{
    s8 current;
    s8 gain;

    current = battle_results_state->stats_50[i].bonus_01 + battle_results_state->levels_34[i];
    if (new_level <= current) {
        gain = 0;
    } else {
        gain = new_level - current;
    }
    battle_results_state->status_ED0[i].flag_00 = 0;
    battle_results_state->levels_34[i] += gain;
}

static inline void flag_events(void)
{
    s16 k;

    for (k = 0; k < 16; k++) {
        if (battle_results_state->events_1538[k].kind_04 == 0x19) {
            battle_results_state->events_1538[k].flags_08 |= 8;
        }
    }
}

void battle_results_award_experience(void)
{
    BattleResultsAwardExperienceConfig *config = &battle_result;
    s32 i;
    s32 *table;
    s32 level;
    s8 new_level;

    for (i = 0; i < battle_results_state->count_0C; i++) {
        if (battle_results_state->members_1C0[i].active_00 == 0) {
            continue;
        }

        battle_results_state->stats_50[i].exp_04 += battle_results_state->gain_10;
        if (battle_results_state->stats_50[i].exp_04 > 99999999) {
            battle_results_state->stats_50[i].exp_04 = 99999999;
        }

        table = config->tables_1C[battle_results_state->stats_50[i].job_00];
        for (level = 0; level < 99; level++) {
            if (table[level] > battle_results_state->stats_50[i].exp_04) {
                battle_results_state->stats_50[i].next_08 =
                    table[level] - battle_results_state->stats_50[i].exp_04;
                new_level = level;
                break;
            }
        }
        if (level >= 99) {
            battle_results_state->stats_50[i].next_08 = -1;
            new_level = 99;
        }

        level_up(i, new_level);
    }

    battle_results_state->gain_10 = 0;
    battle_results_state->phase_04 = 5;
    if (battle_results_state->pending_14F2 == 1) {
        flag_events();
        battle_results_state->pending_14F2 = 0;
    }
}
