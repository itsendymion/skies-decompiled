typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct LevelUpFlagPendingTwinStats {
    s8 job_00;
    u8 bonus_01;
    u8 pad_02[2];
    s32 exp_04;
    s32 next_08;
} LevelUpFlagPendingTwinStats;

typedef struct LevelUpFlagPendingTwinMember {
    u8 active_00;
    u8 pad_01[0x41];
} LevelUpFlagPendingTwinMember;

typedef struct LevelUpFlagPendingTwinStatus {
    u8 flag_00;
    u8 pad_01[0x6D];
} LevelUpFlagPendingTwinStatus;

typedef struct LevelUpFlagPendingTwinEvent {
    u8 pad_00[4];
    s16 kind_04;
    s16 value_06;
    s16 flags_08;
    s16 active_0A;
} LevelUpFlagPendingTwinEvent;

typedef struct LevelUpFlagPendingTwinState {
    u8 pad_00[0xC];
    s32 count_0C;
    s32 delay_10;
    u8 pad_14[0x20];
    s8 levels_34[4];
    u8 pad_38[0x18];
    LevelUpFlagPendingTwinStats stats_50[4];
    u8 pad_80[0x140];
    LevelUpFlagPendingTwinMember members_1C0[4];
    u8 pad_2C8[0xC08];
    LevelUpFlagPendingTwinStatus status_ED0[4];
    u8 pad_1088[0x46A];
    s16 pending_14F2;
    u8 pad_14F4[0x44];
    LevelUpFlagPendingTwinEvent events_1538[16];
} LevelUpFlagPendingTwinState;

typedef struct LevelUpFlagPendingTwinConfig {
    u8 pad_00[0x1C];
    s32 (*tables_1C)[99];
} LevelUpFlagPendingTwinConfig;

extern LevelUpFlagPendingTwinState *battle_results_state;
extern LevelUpFlagPendingTwinConfig battle_result;

/* Flags every pending level-up event once the countdown has run out. */
static inline void flag_events(void)
{
    s16 k;

    for (k = 0; k < 16; k++) {
        if (battle_results_state->events_1538[k].kind_04 == 0x19) {
            battle_results_state->events_1538[k].flags_08 |= 8;
        }
    }
}

s32 level_up_flag_pending_twin(s32 count)
{
    s32 i;
    LevelUpFlagPendingTwinConfig *config = &battle_result;

    for (i = 0; i < count; i++) {
        s32 j;

        if (battle_results_state->delay_10 > 0) {
            battle_results_state->delay_10--;
            if (battle_results_state->pending_14F2 == 0) {
                LevelUpFlagPendingTwinState *state = battle_results_state;

                state->events_1538[15].kind_04 = 0x19;
                state->events_1538[15].value_06 = 0;
                state->events_1538[15].flags_08 = 2;
                state->events_1538[15].active_0A = 1;
                battle_results_state->pending_14F2 = 1;
            }

            for (j = 0; j < battle_results_state->count_0C; j++) {
                if (battle_results_state->members_1C0[j].active_00 != 0) {
                    s8 level;

                    battle_results_state->stats_50[j].exp_04++;
                    if (battle_results_state->stats_50[j].exp_04 > 99999999) {
                        battle_results_state->stats_50[j].exp_04 = 99999999;
                    }

                    level = battle_results_state->stats_50[j].bonus_01 + battle_results_state->levels_34[j];
                    if (level < 99) {
                        if (battle_results_state->stats_50[j].next_08 > 1) {
                            battle_results_state->status_ED0[j].flag_00 = 0;
                            battle_results_state->stats_50[j].next_08--;
                        } else {
                            s32 next = (s8)(level + 1);
                            s32 remaining;

                            if (next == 99 || (s8)(level + 1) == 0) {
                                remaining = -1;
                            } else {
                                s32 *table = config->tables_1C[battle_results_state->stats_50[(s16)j].job_00];

                                remaining = table[next] - table[level];
                            }
                            battle_results_state->stats_50[j].next_08 = remaining;
                            battle_results_state->levels_34[j]++;
                        }
                    }
                }
            }
        }
    }

    if (battle_results_state->delay_10 <= 0) {
        battle_results_state->delay_10 = 0;
        if (battle_results_state->pending_14F2 == 1) {
            flag_events();
            battle_results_state->pending_14F2 = 0;
        }
        return 0;
    }
    return 1;
}
