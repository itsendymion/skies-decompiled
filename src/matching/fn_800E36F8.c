typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

/* Result-screen state; layouts shared with battle_results_step / level_up_flag_pending / battle_results_award_experience / level_up_queue_draw.
 * Field names are hypotheses from those units; widths/offsets follow retail accesses. */
typedef struct BattleResultsLayoutMember {
    s16 id_00;
    s8 level_02;
    u8 pad_03;
} BattleResultsLayoutMember;

typedef struct BattleResultsLayoutStats {
    s8 job_00;
    u8 bonus_01;
    u8 pad_02[2];
    s32 exp_04;
    s32 next_08;
} BattleResultsLayoutStats;

typedef struct BattleResultsLayoutGrowth {
    s32 progress_00[6];
    s16 step_18[6];
    s8 count_24[6];
    s16 total_2A[6];
    u8 pad_36[2];
} BattleResultsLayoutGrowth;

typedef struct BattleResultsLayoutStatus {
    u8 active_00;
    u8 pad_01;
    u8 mode_02;
    u8 pad_03;
    u16 values_04[9];
    u8 pad_16;
    u8 learned_17;
    u8 pad_18[6];
    s8 list_1E[36];
} BattleResultsLayoutStatus;

typedef struct BattleResultsLayoutSlot {
    s16 current_00;
    s8 shown_02[2];
    s16 kind_04[2];
    s16 widgets_08[2];
    f32 value_0C[2];
} BattleResultsLayoutSlot;

typedef struct BattleResultsLayoutWidget {
    u8 pad_00[4];
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x60];
} BattleResultsLayoutWidget;

typedef struct BattleResultsLayoutLink {
    s16 target_00;
    s16 value_02;
} BattleResultsLayoutLink;

typedef struct BattleResultsLayoutEvent {
    u8 pad_00[4];
    s16 type_04;
    s16 value_06;
    s16 flags_08;
    s16 value_0A;
} BattleResultsLayoutEvent;

typedef struct BattleResultsLayoutScreen {
    u32 escaped_00;
    u32 state_04;
    u32 done_08;
    s32 count_0C;
    s32 exp_10;
    s32 gold_14;
    s32 total_18;
    s32 remaining_1C;
    s32 bonus_20;
    s32 shown_24;
    BattleResultsLayoutMember members_28[3];
    s8 pending_34[4];
    s8 mode_38[4];
    u8 pad_3C[4];
    s32 timer_40;
    s32 added_44;
    s32 value_48;
    f32 fade_4C;
    BattleResultsLayoutStats stats_50[4];
    BattleResultsLayoutGrowth growth_80[4];
    u8 pad_160[0x60];
    BattleResultsLayoutStatus status_1C0[4];
    BattleResultsLayoutSlot slots_2C8[4];
    f32 values_318[22];
    u8 panels_370[22][0x18];
    BattleResultsLayoutWidget widgets_580[22];
    u8 growth_EC8[4][0x6E];
    BattleResultsLayoutSlot entries_1080[4];
    u8 pad_10D0[0x420];
    s16 event_index_14F0;
    s16 levelled_14F2;
    u8 pad_14F4[2];
    BattleResultsLayoutLink links_14F6[16];
    u8 pad_1536[2];
    BattleResultsLayoutEvent events_1538[16];
} BattleResultsLayoutScreen;

typedef struct BattleResultsLayoutRecord {
    s8 job_00;
    u8 active_01;
    s8 type_02;
    u8 bonus_03;
    s32 exp_04;
    s32 next_08;
    s8 count_0C[6];
    u8 pad_12[2];
    s32 progress_14[6];
    s16 values_2C[9];
    s8 bits_3E[5];
    u8 pad_43;
} BattleResultsLayoutRecord;

typedef struct BattleResultsLayoutConfig {
    s32 exp_00;
    s32 gold_04;
    s32 total_08;
    BattleResultsLayoutMember members_0C[3];
    s16 flags_18;
    u8 pad_1A[2];
    void *tables_1C;
    BattleResultsLayoutRecord records_20[4];
} BattleResultsLayoutConfig;

extern BattleResultsLayoutScreen *battle_results_state;
extern BattleResultsLayoutConfig battle_result;

extern void *memset(void *ptr, s32 value, unsigned int size);
extern void panel_record_start_two_axis(BattleResultsLayoutWidget *widget, s32 duration, s32 mode, f32 first, f32 second);
extern void panel_record_set_animation_state(BattleResultsLayoutWidget *widget, s32 duration, u16 delay);

static inline BattleResultsLayoutWidget *slot_widget(BattleResultsLayoutScreen *screen, s16 i)
{
    return &screen->widgets_580[screen->slots_2C8[i].widgets_08[screen->slots_2C8[i].current_00]];
}

static inline s16 slot_current(BattleResultsLayoutScreen *screen, s16 i)
{
    return screen->slots_2C8[i].current_00;
}

static inline BattleResultsLayoutWidget *get_widget(s16 index)
{
    return &battle_results_state->widgets_580[index];
}

static inline BattleResultsLayoutSlot *get_slot(s16 index)
{
    BattleResultsLayoutSlot *slot = &battle_results_state->slots_2C8[index];

    return slot;
}

static inline BattleResultsLayoutSlot *get_entry(s16 index)
{
    BattleResultsLayoutSlot *entry = &battle_results_state->entries_1080[index];

    return entry;
}

static inline void push_event(s16 type, s16 value)
{
    s16 index = battle_results_state->event_index_14F0;
    BattleResultsLayoutEvent *event;

    if (index < 0xE) {
        battle_results_state->event_index_14F0 = index + 1;
    } else {
        battle_results_state->event_index_14F0 = 0;
    }
    event = &battle_results_state->events_1538[index];
    event->type_04 = type;
    event->value_06 = value;
    event->flags_08 = 0;
    event->flags_08 |= 1;
    event->value_0A = 0;
}

static inline void show_active_slots(void)
{
    BattleResultsLayoutWidget *widget;
    s32 channel;
    s16 delay;

    for (channel = 0; channel < battle_results_state->count_0C; channel++) {
        if (battle_results_state->status_1C0[channel].active_00 != 0) {
            s16 id;

            widget = slot_widget(battle_results_state, channel);
            widget->x_04 = 320.0f;
            widget->y_08 = 0.0f;
            panel_record_start_two_axis(widget, 6, -1, 0.0f, 0.0f);
            delay = channel + 10;
            panel_record_set_animation_state(widget, 15, delay);
            battle_results_state->slots_2C8[channel].shown_02[slot_current(battle_results_state, channel)] = 1;
            id = channel + 16;
            push_event(6, id);
        } else {
            widget = slot_widget(battle_results_state, channel);
            widget->x_04 = 320.0f;
            widget->y_08 = 0.0f;
            panel_record_start_two_axis(widget, 1, -1, 320.0f, 0.0f);
            panel_record_set_animation_state(widget, 15, 0);
        }
    }
}

void battle_results_layout(void)
{
    f32 defaults[22] = {
        -375.0f, -350.0f, -325.0f, -300.0f, -400.0f, -425.0f, -450.0f, -475.0f,
        -500.0f, -525.0f, -550.0f, -575.0f, -100.0f, -125.0f, -150.0f, -175.0f,
        -200.0f, -225.0f, -250.0f, -275.0f, -600.0f, -650.0f,
    };
    BattleResultsLayoutWidget *widget;
    BattleResultsLayoutSlot *slot;
    BattleResultsLayoutSlot *entry;
    BattleResultsLayoutConfig *config;
    BattleResultsLayoutRecord *record;
    BattleResultsLayoutStats *stats;
    BattleResultsLayoutGrowth *growth;
    BattleResultsLayoutStatus *status;
    s16 i;
    s16 j;
    s16 n;
    s16 delay;

    for (i = 0; i < 22; i++) {
        widget = get_widget(i);
        widget->x_04 = 0.0f;
        widget->y_08 = 0.0f;
        panel_record_start_two_axis(widget, 1, -1, 0.0f, 0.0f);
        panel_record_set_animation_state(widget, 15, 0);
        battle_results_state->values_318[i] = defaults[i];
    }

    widget = &battle_results_state->widgets_580[21];
    widget->x_04 = 0.0f;
    widget->y_08 = 120.0f;
    panel_record_start_two_axis(widget, 1, -1, 0.0f, 120.0f);
    panel_record_set_animation_state(widget, 15, 0);

    for (i = 0; i < 4; i++) {
        slot = get_slot(i);
        memset(slot, 0, sizeof(BattleResultsLayoutSlot));
        slot->widgets_08[slot->current_00] = i + 4;
        slot->kind_04[slot->current_00] = 1;
        slot->value_0C[slot->current_00] = battle_results_state->values_318[i + 4];

        entry = get_entry(i);
        memset(entry, 0, sizeof(BattleResultsLayoutSlot));
        entry->widgets_08[0] = i + 12;
        entry->kind_04[0] = i;
        entry->value_0C[0] = battle_results_state->values_318[i + 12];
        widget = &battle_results_state->widgets_580[i + 12];
        widget->x_04 = -320.0f;
        widget->y_08 = 0.0f;
        panel_record_start_two_axis(widget, 1, -1, -320.0f, 0.0f);
        panel_record_set_animation_state(widget, 15, 0);

        entry->widgets_08[1] = i + 16;
        entry->kind_04[1] = i + 4;
        entry->value_0C[1] = battle_results_state->values_318[i + 16];
        widget = &battle_results_state->widgets_580[i + 16];
        widget->x_04 = -320.0f;
        widget->y_08 = 0.0f;
        panel_record_start_two_axis(widget, 1, -1, -320.0f, 0.0f);
        panel_record_set_animation_state(widget, 15, 0);

        for (j = 0; j < 36; j++) {
            battle_results_state->status_1C0[i].list_1E[j] = -1;
        }
        battle_results_state->status_1C0[i].active_00 = 1;
    }

    battle_results_state->members_28[0].id_00 = -1;
    battle_results_state->members_28[0].level_02 = 0;
    battle_results_state->members_28[1].id_00 = -1;
    battle_results_state->members_28[1].level_02 = 0;
    battle_results_state->members_28[2].id_00 = -1;
    battle_results_state->members_28[2].level_02 = 0;

    for (i = 0; i < 16; i++) {
        battle_results_state->events_1538[i].type_04 = -1;
        battle_results_state->links_14F6[i].target_00 = -1;
        battle_results_state->links_14F6[i].value_02 = 0;
    }

    config = &battle_result;
    if (config->flags_18 & 1) {
        battle_results_state->value_48 = 1;
    } else {
        battle_results_state->value_48 = 0;
    }
    if (config->flags_18 & 2) {
        battle_results_state->escaped_00 = 1;
    } else {
        battle_results_state->escaped_00 = 0;
    }
    battle_results_state->exp_10 = config->exp_00;
    battle_results_state->gold_14 = config->gold_04;
    battle_results_state->total_18 = config->total_08;
    battle_results_state->shown_24 = 0;
    battle_results_state->remaining_1C = battle_results_state->exp_10;
    battle_results_state->bonus_20 = battle_results_state->gold_14;
    battle_results_state->members_28[0].id_00 = config->members_0C[0].id_00;
    battle_results_state->members_28[0].level_02 = config->members_0C[0].level_02;
    battle_results_state->members_28[1].id_00 = config->members_0C[1].id_00;
    battle_results_state->members_28[1].level_02 = config->members_0C[1].level_02;
    battle_results_state->members_28[2].id_00 = config->members_0C[2].id_00;
    battle_results_state->members_28[2].level_02 = config->members_0C[2].level_02;

    for (i = 0; i < 4; i++) {
        record = &config->records_20[i];
        stats = &battle_results_state->stats_50[i];
        status = &battle_results_state->status_1C0[i];
        stats->job_00 = record->job_00;
        if (stats->job_00 >= 0) {
            status->active_00 = record->active_01;
            battle_results_state->count_0C++;
        }
    }

    for (i = 0; i < battle_results_state->count_0C; i++) {
        record = &config->records_20[i];
        stats = &battle_results_state->stats_50[i];
        growth = &battle_results_state->growth_80[i];
        status = &battle_results_state->status_1C0[i];
        stats->bonus_01 = record->bonus_03;
        stats->exp_04 = record->exp_04;
        if (stats->bonus_01 >= 99) {
            stats->next_08 = -1;
        } else {
            stats->next_08 = record->next_08;
        }
        if (status->active_00 != 0) {
            growth->progress_00[0] = record->progress_14[0];
            growth->progress_00[1] = record->progress_14[1];
            growth->progress_00[2] = record->progress_14[2];
            growth->progress_00[3] = record->progress_14[3];
            growth->progress_00[4] = record->progress_14[4];
            growth->progress_00[5] = record->progress_14[5];
            growth->count_24[0] = record->count_0C[0];
            growth->count_24[1] = record->count_0C[1];
            growth->count_24[2] = record->count_0C[2];
            growth->count_24[3] = record->count_0C[3];
            growth->count_24[4] = record->count_0C[4];
            growth->count_24[5] = record->count_0C[5];
            switch (record->type_02) {
            case 0:
                for (j = 0; j < battle_results_state->count_0C; j++) {
                    battle_results_state->growth_80[j].step_18[0]++;
                }
                growth->step_18[0]++;
                break;
            case 1:
                for (j = 0; j < battle_results_state->count_0C; j++) {
                    battle_results_state->growth_80[j].step_18[1]++;
                }
                growth->step_18[1]++;
                break;
            case 2:
                for (j = 0; j < battle_results_state->count_0C; j++) {
                    battle_results_state->growth_80[j].step_18[2]++;
                }
                growth->step_18[2]++;
                break;
            case 3:
                for (j = 0; j < battle_results_state->count_0C; j++) {
                    battle_results_state->growth_80[j].step_18[3]++;
                }
                growth->step_18[3]++;
                break;
            case 4:
                for (j = 0; j < battle_results_state->count_0C; j++) {
                    battle_results_state->growth_80[j].step_18[4]++;
                }
                growth->step_18[4]++;
                break;
            case 5:
                for (j = 0; j < battle_results_state->count_0C; j++) {
                    battle_results_state->growth_80[j].step_18[5]++;
                }
                growth->step_18[5]++;
                break;
            }
            status->values_04[0] = record->values_2C[5];
            status->values_04[1] = record->values_2C[8];
            status->values_04[2] = record->values_2C[6];
            status->values_04[3] = record->values_2C[0];
            status->values_04[4] = record->values_2C[2];
            status->values_04[5] = record->values_2C[1];
            status->values_04[6] = record->values_2C[3];
            status->values_04[7] = record->values_2C[4];
            status->values_04[8] = record->values_2C[7];
            n = 0;
            for (j = 0; j < 36; j++) {
                if ((record->bits_3E[j / 8] >> (j % 8)) & 1) {
                    status->list_1E[n++] = j;
                }
            }
        } else {
            growth->step_18[0] = -1;
            growth->step_18[1] = -1;
            growth->step_18[2] = -1;
            growth->step_18[3] = -1;
            growth->step_18[4] = -1;
            growth->step_18[5] = -1;
        }
    }

    for (i = 0; i < battle_results_state->count_0C; i++) {
        growth = &battle_results_state->growth_80[i];
        if (growth->step_18[0] <= 0 || growth->progress_00[0] < 0) {
            growth->total_2A[0] = -1;
        } else {
            growth->total_2A[0] = 0;
        }
        if (growth->step_18[1] <= 0 || growth->progress_00[1] < 0) {
            growth->total_2A[1] = -1;
        } else {
            growth->total_2A[1] = 0;
        }
        if (growth->step_18[2] <= 0 || growth->progress_00[2] < 0) {
            growth->total_2A[2] = -1;
        } else {
            growth->total_2A[2] = 0;
        }
        if (growth->step_18[3] <= 0 || growth->progress_00[3] < 0) {
            growth->total_2A[3] = -1;
        } else {
            growth->total_2A[3] = 0;
        }
        if (growth->step_18[4] <= 0 || growth->progress_00[4] < 0) {
            growth->total_2A[4] = -1;
        } else {
            growth->total_2A[4] = 0;
        }
        if (growth->step_18[5] <= 0 || growth->progress_00[5] < 0) {
            growth->total_2A[5] = -1;
        } else {
            growth->total_2A[5] = 0;
        }
    }

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            if (battle_results_state->status_1C0[i].values_04[j] != 0) {
                battle_results_state->status_1C0[i].mode_02 = 7;
                break;
            }
        }
    }

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 36; j++) {
            if (battle_results_state->status_1C0[i].list_1E[j] >= 0) {
                battle_results_state->status_1C0[i].learned_17++;
            }
        }
    }

    widget = &battle_results_state->widgets_580[20];
    widget->x_04 = 0.0f;
    widget->y_08 = -120.0f;
    panel_record_start_two_axis(widget, 8, -1, 0.0f, 0.0f);
    panel_record_set_animation_state(widget, 15, 10);
    push_event(6, 18);

    for (i = 0; i < battle_results_state->count_0C; i++) {
        widget = get_widget(i);
        widget->x_04 = -320.0f;
        widget->y_08 = 0.0f;
        panel_record_start_two_axis(widget, 6, -1, 0.0f, 0.0f);
        delay = i + 10;
        panel_record_set_animation_state(widget, 15, delay);
        push_event(4, i + 16);
    }

    if (battle_results_state->total_18 <= 0) {
        show_active_slots();
    } else {
        for (i = 0; i < battle_results_state->count_0C; i++) {
            widget = slot_widget(battle_results_state, i);
            widget->x_04 = 320.0f;
            widget->y_08 = 0.0f;
            panel_record_start_two_axis(widget, 1, -1, 320.0f, 0.0f);
            panel_record_set_animation_state(widget, 15, 0);
        }
    }

    battle_results_state->timer_40 = 0;
    battle_results_state->added_44 = 0;
    battle_results_state->fade_4C = 0.0f;
}
