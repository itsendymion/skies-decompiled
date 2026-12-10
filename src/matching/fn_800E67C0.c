typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn800E67C0Stats {
    s8 job_00;
    u8 bonus_01;
    u8 pad_02[2];
    s32 exp_04;
    s32 next_08;
} Fn800E67C0Stats;

typedef struct Fn800E67C0Member {
    u8 active_00;
    u8 pad_01[0x41];
} Fn800E67C0Member;

typedef struct Fn800E67C0Status {
    u8 flag_00;
    u8 slots_01[0x6D];
} Fn800E67C0Status;

typedef struct Fn800E67C0Event {
    u8 pad_00[4];
    s16 kind_04;
    s16 value_06;
    s16 flags_08;
    s16 active_0A;
} Fn800E67C0Event;

typedef struct Fn800E67C0Growth {
    s32 progress_00[6];
    s16 step_18[6];
    s8 count_24[6];
    s16 total_2A[6];
    u8 pad_36[2];
} Fn800E67C0Growth;

typedef struct Fn800E67C0State {
    u8 pad_00[0xC];
    s32 count_0C;
    u8 pad_10[4];
    s32 delay_14;
    u8 pad_18[0x1C];
    s8 levels_34[4];
    u8 pad_38[0x18];
    Fn800E67C0Stats stats_50[4];
    Fn800E67C0Growth growth_80[4];
    u8 pad_160[0x60];
    Fn800E67C0Member members_1C0[4];
    u8 pad_2C8[0xC08];
    Fn800E67C0Status status_ED0[4];
    u8 pad_1088[0x46A];
    s16 pending_14F2;
    u8 pad_14F4[0x44];
    Fn800E67C0Event events_1538[16];
} Fn800E67C0State;

typedef struct Fn800E67C0Tables {
    s32 exp_000[6][99];
    s16 growth_948[6][6][6];
} Fn800E67C0Tables;

typedef struct Fn800E67C0Config {
    u8 pad_00[0x1C];
    Fn800E67C0Tables *tables_1C;
} Fn800E67C0Config;

extern Fn800E67C0State *battle_results_state;
extern Fn800E67C0Config battle_result;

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

s32 level_up_flag_pending(s32 count)
{
    Fn800E67C0Config *config = &battle_result;

    for (; count > 0; count--) {
        s32 j;

        if (battle_results_state->delay_14 > 0) {
            battle_results_state->delay_14--;
            if (battle_results_state->pending_14F2 == 0) {
                Fn800E67C0State *state = battle_results_state;

                state->events_1538[15].kind_04 = 0x19;
                state->events_1538[15].value_06 = 0;
                state->events_1538[15].flags_08 = 2;
                state->events_1538[15].active_0A = 1;
                battle_results_state->pending_14F2 = 1;
            }

            for (j = 0; j < battle_results_state->count_0C; j++) {
                s32 k;
                s32 *progress;
                s16 *step;
                s8 *count;
                s16 *total;

                if (battle_results_state->members_1C0[j].active_00 == 0) {
                    continue;
                }
                for (k = 0, progress = battle_results_state->growth_80[j].progress_00,
                     step = battle_results_state->growth_80[j].step_18,
                     count = battle_results_state->growth_80[j].count_24,
                     total = battle_results_state->growth_80[j].total_2A;
                     k < 6; k++, progress++, step++, count++, total++) {
                    s8 reached;
                    s32 remaining;

                    if (*step == 0 || *progress <= 0) {
                        continue;
                    }
                    *total += *step;
                    if (*progress > *step) {
                        *progress -= *step;
                        continue;
                    }
                    (*count)++;
                    reached = *count;
                    if (reached == 6 || *count == 0) {
                        remaining = -1;
                    } else {
                        Fn800E67C0Tables *tables = config->tables_1C;
                        s8 job = battle_results_state->stats_50[(s16)j].job_00;

                        remaining = tables->growth_948[job][(s8)k][reached] -
                                    tables->growth_948[job][(s8)k][(s8)(*count - 1)];
                    }
                    *progress = remaining - (*step - *progress);
                    battle_results_state->status_ED0[j].flag_00 = 1;
                    battle_results_state->status_ED0[j].slots_01[battle_results_state->levels_34[j]] = k;
                    battle_results_state->levels_34[j]++;
                }
            }
        }
    }

    if (battle_results_state->delay_14 <= 0) {
        battle_results_state->delay_14 = 0;
        if (battle_results_state->pending_14F2 == 1) {
            flag_events();
            battle_results_state->pending_14F2 = 0;
        }
        return 0;
    }
    return 1;
}
