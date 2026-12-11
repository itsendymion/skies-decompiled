typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleResultsStepMember {
    s16 id_00;
    s8 level_02;
    u8 pad_03;
} BattleResultsStepMember;

typedef struct BattleResultsStepStatus {
    u8 pending_00;
    u8 pad_01;
    u8 mode_02;
    u8 pad_03[0x14];
    u8 learned_17;
    u8 pad_18[0x2A];
} BattleResultsStepStatus;

typedef struct BattleResultsStepSlot {
    s16 current_00;
    s8 shown_02[6];
    s16 widgets_08[6];
} BattleResultsStepSlot;

typedef struct BattleResultsStepPanel {
    s16 flags_00;
    u8 pad_02[0x02];
    u32 color_04;
    u32 color_08;
    u32 color_0c;
    s16 value_10;
    s16 value_12;
    s16 value_14;
    s16 value_16;
} BattleResultsStepPanel;

typedef struct BattleResultsStepWidget {
    u8 pad_00[0x04];
    f32 x_04;
    f32 y_08;
    u8 pad_0c[0x38];
    s16 value_44;
    u8 pad_46[0x26];
} BattleResultsStepWidget;

typedef struct BattleResultsStepGrowth {
    s16 value_00;
    s16 value_02;
    u8 pad_04[0x04];
    u8 active_08;
    u8 list_09[99];
    u8 flag_6c;
    u8 flag_6d;
} BattleResultsStepGrowth;

typedef struct BattleResultsStepEvent {
    u8 pad_00[0x04];
    s16 type_04;
    s16 value_06;
    s16 flags_08;
    s16 value_0a;
} BattleResultsStepEvent;

typedef struct BattleResultsStepScreen {
    u32 escaped_00;
    u32 state_04;
    u32 done_08;
    s32 count_0c;
    s32 exp_10;
    s32 gold_14;
    s32 total_18;
    s32 remaining_1c;
    s32 bonus_20;
    s32 shown_24;
    BattleResultsStepMember members_28[3];
    s8 pending_34[4];
    s8 mode_38[4];
    u8 pad_3c[0x04];
    s32 timer_40;
    s32 added_44;
    s32 value_48;
    f32 fade_4c;
    u8 pad_050[0x170];
    BattleResultsStepStatus status_1c0[4];
    BattleResultsStepSlot slots_2c8[4];
    u8 pad_318[0x58];
    BattleResultsStepPanel panels_370[22];
    BattleResultsStepWidget widgets_580[22];
    BattleResultsStepGrowth growth_ec8[4];
    u8 pad_1080[0x470];
    s16 event_index_14f0;
    s16 levelled_14f2;
    u8 pad_14f4[0x44];
    BattleResultsStepEvent events_1538[16];
} BattleResultsStepScreen;

extern BattleResultsStepScreen *battle_results_state;
extern s32 battle_results_run_state;

typedef struct BattleResultsStepPad {
    u32 held_00;
    u8 pad_04[4];
    u32 pressed_08;
} BattleResultsStepPad;

extern BattleResultsStepPad *pad_record_table[];
extern const f32 lbl_80349778;
extern const f32 lbl_8034977C;
extern const f32 lbl_80349780;
extern const f32 lbl_80349784;
extern const f32 lbl_80349788;
extern const f32 lbl_80349790;

extern void panel_record_finish_animation(BattleResultsStepWidget *widget);
extern s32 panel_record_is_animating(BattleResultsStepWidget *widget);
extern void panel_record_start_two_axis(BattleResultsStepWidget *widget, s32 duration, s32 mode, f32 first, f32 second);
extern void panel_record_set_animation_state(BattleResultsStepWidget *widget, s32 duration, u16 delay);
extern s32 level_up_flag_pending_twin(s32 count);
extern void battle_results_award_experience(void);
extern s32 battle_results_update_member_panels(s32 kind, s32 duration, s32 selector);
extern s32 level_up_flag_pending(s32 count);
extern void battle_results_draw_parchment(s16 value);
extern void battle_results_draw_number_panel(s32 first, u32 second, s32 third);
extern void battle_results_draw_level_rows(void);
extern void battle_results_draw_party_panel(void);
extern void battle_results_advance_level_up_queue(void);
extern void battle_results_draw_member_rows(void);
extern void battle_results_sounds_step(void);

static inline BattleResultsStepWidget *fn_800E4644_slot_widget(BattleResultsStepScreen *screen, s16 i)
{
    return &screen->widgets_580[screen->slots_2c8[i].widgets_08[screen->slots_2c8[i].current_00]];
}

static inline BattleResultsStepPanel *fn_800E4644_slot_panel(BattleResultsStepScreen *screen, s16 i)
{
    return &screen->panels_370[screen->slots_2c8[i].widgets_08[screen->slots_2c8[i].current_00]];
}

static inline s16 fn_800E4644_current(BattleResultsStepScreen *screen, s16 i)
{
    return screen->slots_2c8[i].current_00;
}

static inline void fn_800E4644_push_event(s16 type, s16 value)
{
    s16 index = battle_results_state->event_index_14f0;
    BattleResultsStepEvent *event;

    if (index < 0xE) {
        battle_results_state->event_index_14f0 = index + 1;
    } else {
        battle_results_state->event_index_14f0 = 0;
    }
    event = &battle_results_state->events_1538[index];
    event->type_04 = type;
    event->value_06 = value;
    event->flags_08 = 0;
    event->flags_08 |= 1;
    event->value_0a = 0;
}

static inline s16 fn_800E4644_count_busy(void)
{
    s16 busy = 0;
    s16 i;

    for (i = 0; i < battle_results_state->count_0c; i++) {
        if (panel_record_is_animating(fn_800E4644_slot_widget(battle_results_state, i)) == 1) {
            busy++;
        }
    }
    return busy;
}

static inline void fn_800E4644_fade_panel(BattleResultsStepPanel *panel, s16 duration, u32 start, u32 end)
{
    panel->value_10 = duration;
    panel->value_16 = 0;
    panel->value_12 = 0;
    panel->value_14 = 0;
    panel->color_08 = start;
    panel->color_04 = start;
    panel->color_0c = end;
    panel->flags_00 |= 2;
    panel->flags_00 &= ~0x38;
}

static inline void fn_800E4644_show_panel(BattleResultsStepPanel *panel)
{
    panel->flags_00 |= 0x30;
    panel->flags_00 &= ~0x8000;
}

static inline void fn_800E4644_show_slot(BattleResultsStepScreen *screen, s16 i)
{
    BattleResultsStepPanel *panel = &screen->panels_370[screen->slots_2c8[i].widgets_08[screen->slots_2c8[i].current_00]];

    panel->flags_00 |= 0x30;
    panel->flags_00 &= ~0x8000;
}

static inline void fn_800E4644_hide_slot(BattleResultsStepScreen *screen, s16 i)
{
    BattleResultsStepPanel *panel = &screen->panels_370[screen->slots_2c8[i].widgets_08[screen->slots_2c8[i].current_00]];

    panel->flags_00 &= ~0x10;
    panel->flags_00 &= ~0x8000;
}

static inline s16 fn_800E4644_any_member(BattleResultsStepScreen *screen)
{
    s16 i;

    for (i = 0; i < 3; i++) {
        if (screen->members_28[i].id_00 >= 0) {
            return 1;
        }
    }
    return 0;
}

static inline void fn_800E4644_clear_widgets(void)
{
    s16 i;

    for (i = 0; i < 22; i++) {
        if (i < 12 || i >= 20) {
            battle_results_state->widgets_580[i].value_44 = 0;
            battle_results_state->panels_370[i].value_16 = 0;
        }
    }
}

static inline void fn_800E4644_clear_status_widgets(void)
{
    s16 i;

    for (i = 12; i < 20; i++) {
        battle_results_state->widgets_580[i].value_44 = 0;
        battle_results_state->panels_370[i].value_16 = 0;
    }
}

static inline void fn_800E4644_clear_events(void)
{
    s16 i;

    for (i = 0; i < 16; i++) {
        battle_results_state->events_1538[i].value_06 = 0;
    }
}

static inline s16 fn_800E4644_count_pending(void)
{
    s16 i;
    s16 pending;

    for (i = pending = 0; i < battle_results_state->count_0c; i++) {
        if (battle_results_state->pending_34[i] != 0 || battle_results_state->mode_38[i] != 0 || battle_results_state->growth_ec8[i].value_00 != 0 ||
            battle_results_state->growth_ec8[i].value_02 != 0) {
            pending++;
        }
    }
    return pending;
}

static inline s16 fn_800E4644_count_modes(BattleResultsStepScreen *screen)
{
    s16 count;
    s16 i;

    for (i = count = 0; i < screen->count_0c; i++) {
        if (screen->status_1c0[i].mode_02 != 0) {
            count++;
        }
    }
    return count;
}

static inline s16 fn_800E4644_step_shown(s32 step)
{
    if (battle_results_state->total_18 - battle_results_state->shown_24 >= step) {
        battle_results_state->shown_24 += step;
    } else {
        battle_results_state->shown_24 = battle_results_state->total_18;
        return 0;
    }
    return 1;
}

static inline s16 fn_800E4644_slot_widget_index(BattleResultsStepScreen *screen, s16 i)
{
    return screen->slots_2c8[i].widgets_08[screen->slots_2c8[i].current_00];
}

static inline void fn_800E4644_show_pending_slots(void)
{
    BattleResultsStepWidget *widget;
    s32 channel;

    for (channel = 0; channel < battle_results_state->count_0c; channel++) {
        if (battle_results_state->status_1c0[channel].pending_00 != 0) {
            s16 id;

            widget = fn_800E4644_slot_widget(battle_results_state, channel);
            widget->x_04 = lbl_80349788;
            widget->y_08 = lbl_80349778;
            panel_record_start_two_axis(widget, 6, -1, lbl_80349778, lbl_80349778);
            panel_record_set_animation_state(widget, 0xF, channel);
            battle_results_state->slots_2c8[channel].shown_02[fn_800E4644_current(battle_results_state, channel)] = 1;
            id = channel + 6;
            fn_800E4644_push_event(6, id);
        } else {
            widget = fn_800E4644_slot_widget(battle_results_state, channel);
            widget->x_04 = lbl_80349788;
            widget->y_08 = lbl_80349778;
            panel_record_start_two_axis(widget, 1, -1, lbl_80349788, lbl_80349778);
            panel_record_set_animation_state(widget, 0xF, 0);
        }
    }
}

static inline void fn_800E4644_reset_growth(void)
{
    s32 j;
    s32 k;

    for (j = 0; j < battle_results_state->count_0c; j++) {
        battle_results_state->growth_ec8[j].active_08 = 1;
        for (k = 0; k < 99; k++) {
            battle_results_state->growth_ec8[j].list_09[k] = 0;
        }
        battle_results_state->growth_ec8[j].flag_6c = 0;
        battle_results_state->growth_ec8[j].flag_6d = 0;
    }
}

static inline void fn_800E4644_flag_events(void)
{
    s16 k;

    for (k = 0; k < 16; k++) {
        if (battle_results_state->events_1538[k].type_04 == 0x19) {
            battle_results_state->events_1538[k].flags_08 |= 8;
        }
    }
}

static inline s16 fn_800E4644_count_learned(void)
{
    s16 i;
    s16 count;

    for (i = count = 0; i < battle_results_state->count_0c; i++) {
        if (battle_results_state->status_1c0[i].learned_17 != 0) {
            count++;
        }
    }
    return count;
}

static inline void fn_800E4644_close_summary(void)
{
    BattleResultsStepWidget *summary;

    if (fn_800E4644_any_member(battle_results_state)) {
        summary = &battle_results_state->widgets_580[21];
        summary->x_04 = lbl_80349778;
        summary->y_08 = lbl_80349778;
        panel_record_start_two_axis(summary, 8, -1, lbl_80349778, lbl_8034977C);
        panel_record_set_animation_state(summary, 0xF, 0);
        fn_800E4644_push_event(4, 0);
    }
}

static inline void fn_800E4644_close_title(void)
{
    BattleResultsStepWidget *title = &battle_results_state->widgets_580[20];

    title->x_04 = lbl_80349778;
    title->y_08 = lbl_80349778;
    panel_record_start_two_axis(title, 8, -1, lbl_80349778, lbl_80349784);
    panel_record_set_animation_state(title, 0xF, 0);
    fn_800E4644_push_event(6, 0);
}

static inline void fn_800E4644_close_slot(s16 i, s16 delay)
{
    BattleResultsStepWidget *widget = &battle_results_state->widgets_580[fn_800E4644_slot_widget_index(battle_results_state, i)];

    widget->x_04 = lbl_80349778;
    widget->y_08 = lbl_80349778;
    panel_record_start_two_axis(widget, 6, -1, lbl_80349788, lbl_80349778);
    panel_record_set_animation_state(widget, 0xF, delay);
    fn_800E4644_push_event(4, i + 7);
}

void battle_results_step(void)
{
    BattleResultsStepWidget *widget;
    s16 i;
    s16 result;

    switch (battle_results_state->state_04) {
    case 0:
        if (battle_results_state->remaining_1c <= 0 && battle_results_state->added_44 == 0) {
            battle_results_state->timer_40 += 0x41;
            battle_results_state->added_44 = 1;
        }
        if (pad_record_table[0]->pressed_08 & 0x100) {
            battle_results_state->timer_40 = 0x55;
        }
        if (battle_results_state->timer_40 >= 0x55) {
            for (i = 0; i < 22; i++) {
                battle_results_state->panels_370[i].flags_00 |= 8;
                panel_record_finish_animation(&battle_results_state->widgets_580[i]);
            }
            battle_results_state->state_04 = 1;
            battle_results_state->fade_4c = 1.0f;
        }
        if (battle_results_state->fade_4c < 1.0f) {
            battle_results_state->fade_4c += lbl_80349790;
        }
        battle_results_state->timer_40++;
        break;
    case 1:
        if (battle_results_state->total_18 <= 0) {
            battle_results_state->state_04 = 3;
            battle_results_state->levelled_14f2 = 0;
        } else {
            s16 idle = 1;

            for (i = 0; i < battle_results_state->count_0c; i++) {
                if (panel_record_is_animating(&battle_results_state->widgets_580[i]) == 1) {
                    idle = 0;
                }
            }
            if (idle == 1) {
                BattleResultsStepEvent *event;

                battle_results_state->state_04 = 2;
                battle_results_state->levelled_14f2 = 1;
                event = &battle_results_state->events_1538[15];
                event->type_04 = 0x19;
                event->value_06 = 0;
                event->flags_08 = 2;
                event->value_0a = 1;
                fn_800E4644_fade_panel(&battle_results_state->panels_370[20], 0xF, 0xFF160800, 0xFF16FF00);
                fn_800E4644_show_panel(&battle_results_state->panels_370[20]);
            }
        }
        break;
    case 2: {

        if (pad_record_table[0]->pressed_08 & 0x100) {
            result = fn_800E4644_step_shown(battle_results_state->total_18);
        } else {
            result = fn_800E4644_step_shown(0xE);
        }
        if (!result) {
            fn_800E4644_show_pending_slots();
            battle_results_state->state_04 = 3;
            if (battle_results_state->levelled_14f2 == 1) {
                fn_800E4644_flag_events();
                battle_results_state->levelled_14f2 = 0;
                fn_800E4644_push_event(0x18, 0);
            }
        }
        break;
    }
    case 3:
        if (fn_800E4644_count_busy() == 0) {
            for (i = 0; i < battle_results_state->count_0c; i++) {
                fn_800E4644_fade_panel(fn_800E4644_slot_panel(battle_results_state, i), 0xF, 0xFF160800, 0xFF16FF00);
                fn_800E4644_show_slot(battle_results_state, i);
            }
            fn_800E4644_fade_panel(&battle_results_state->panels_370[20], 0xF, 0xFF160800, 0xFF16FF00);
            fn_800E4644_show_panel(&battle_results_state->panels_370[20]);
            battle_results_state->timer_40 = 0;
            battle_results_state->fade_4c = 1.0f;
            battle_results_state->state_04 = 4;
            battle_results_state->timer_40 = 0;
            if (battle_results_state->remaining_1c <= 0) {
                if (battle_results_state->bonus_20 <= 0) {
                    battle_results_state->state_04 = 0xD;
                }
                battle_results_state->added_44 = 0;
            }
        }
        break;
    case 4:
        if (pad_record_table[0]->pressed_08 & 0x100) {
            battle_results_award_experience();
            for (i = 0; i < battle_results_state->count_0c; i++) {
                fn_800E4644_hide_slot(battle_results_state, i);
            }
        } else if (battle_results_state->timer_40 >= 0x1E) {
            result = level_up_flag_pending_twin(0xE);
            if (result == 0) {
                battle_results_state->state_04 = 5;
                battle_results_state->timer_40 = 0;
                for (i = 0; i < battle_results_state->count_0c; i++) {
                    fn_800E4644_hide_slot(battle_results_state, i);
                }
            }
        } else {
            battle_results_state->timer_40++;
        }
        break;
    case 5:
        if (fn_800E4644_count_pending() == 0) {
            if (fn_800E4644_count_modes(battle_results_state) != 0) {
                battle_results_update_member_panels(2, 8, 0x3C);
            }
            battle_results_state->state_04 = 6;
        }
        break;
    case 6:
    case 7:
    case 8:
        if (pad_record_table[0]->pressed_08 & 0x100) {
            fn_800E4644_clear_widgets();
            fn_800E4644_clear_events();
        }
        if (fn_800E4644_count_busy() == 0) {
            for (i = result = 0; i < battle_results_state->count_0c; i++) {
                if (battle_results_state->status_1c0[i].mode_02 != 0) {
                    result++;
                }
            }
            if (result != 0) {
                battle_results_state->state_04 = 6;
                battle_results_update_member_panels(2, 8, 0x3C);
            } else {
                if (battle_results_state->escaped_00 == 0 && battle_results_state->gold_14 != 0) {
                    battle_results_update_member_panels(5, 8, 0x3C);
                    battle_results_state->timer_40 = 0;
                    battle_results_state->state_04 = 9;
                    battle_results_state->mode_38[0] = 3;
                    battle_results_state->mode_38[1] = 3;
                    battle_results_state->mode_38[2] = 3;
                    battle_results_state->mode_38[3] = 3;
                } else {
                    if (fn_800E4644_any_member(battle_results_state)) {
                        widget = &battle_results_state->widgets_580[21];
                        widget->x_04 = lbl_80349778;
                        widget->y_08 = lbl_8034977C;
                        panel_record_start_two_axis(widget, 8, -1, lbl_80349778, lbl_80349778);
                        panel_record_set_animation_state(widget, 0xF, 0x3C);
                        fn_800E4644_push_event(6, 0x3F);
                        fn_800E4644_push_event(0xB, 0x44);
                        battle_results_state->state_04 = 0xC;
                        battle_results_state->mode_38[0] = 3;
                        battle_results_state->mode_38[1] = 3;
                        battle_results_state->mode_38[2] = 3;
                        battle_results_state->mode_38[3] = 3;
                    } else {
                        battle_results_state->state_04 = 0xD;
                        battle_results_state->timer_40 = 0;
                    }
                }
                battle_results_state->done_08 = 0;
            }
        }
        break;
    case 9:
        if (pad_record_table[0]->pressed_08 & 0x100) {
            fn_800E4644_clear_widgets();
            fn_800E4644_clear_status_widgets();
            fn_800E4644_clear_events();
        }
        if (battle_results_state->done_08 != 0) {
            if (pad_record_table[0]->pressed_08 & 0x100) {
                level_up_flag_pending(battle_results_state->gold_14);
                battle_results_state->state_04 = 10;
                for (i = 0; i < battle_results_state->count_0c; i++) {
                    fn_800E4644_hide_slot(battle_results_state, i);
                }
            } else if (battle_results_state->timer_40 >= 0x1E) {
                result = level_up_flag_pending(1);
                if (result == 0) {
                    if (fn_800E4644_count_learned() != 0) {
                        battle_results_state->state_04 = 10;
                        for (i = 0; i < battle_results_state->count_0c; i++) {
                            fn_800E4644_hide_slot(battle_results_state, i);
                        }
                    } else {
                        if (fn_800E4644_any_member(battle_results_state)) {
                            widget = &battle_results_state->widgets_580[21];
                            widget->x_04 = lbl_80349778;
                            widget->y_08 = lbl_8034977C;
                            panel_record_start_two_axis(widget, 8, -1, lbl_80349778, lbl_80349778);
                            panel_record_set_animation_state(widget, 0xF, 0x3C);
                            fn_800E4644_push_event(6, 0x3F);
                            fn_800E4644_push_event(0xB, 0x44);
                            battle_results_state->state_04 = 0xC;
                            battle_results_state->mode_38[0] = 3;
                            battle_results_state->mode_38[1] = 3;
                            battle_results_state->mode_38[2] = 3;
                            battle_results_state->mode_38[3] = 3;
                        } else {
                            battle_results_state->state_04 = 0xD;
                            battle_results_state->timer_40 = 0;
                        }
                    }
                }
            } else {
                battle_results_state->timer_40++;
            }
        } else if (fn_800E4644_count_busy() == 0) {
            battle_results_state->done_08 = 1;
            for (i = 0; i < battle_results_state->count_0c; i++) {
                fn_800E4644_fade_panel(fn_800E4644_slot_panel(battle_results_state, i), 0xF, 0xFF160800, 0xFF16FF00);
                fn_800E4644_show_slot(battle_results_state, i);
            }
            fn_800E4644_fade_panel(&battle_results_state->panels_370[20], 0xF, 0xFF160800, 0xFF16FF00);
            fn_800E4644_show_panel(&battle_results_state->panels_370[20]);
            fn_800E4644_reset_growth();
        }
        break;
    case 10:
        if (fn_800E4644_count_pending() == 0) {
            if (fn_800E4644_count_learned() != 0) {
                battle_results_update_member_panels(6, 8, 0x3C);
                battle_results_state->state_04 = 0xB;
            } else {
                if (fn_800E4644_any_member(battle_results_state)) {
                    widget = &battle_results_state->widgets_580[21];
                    widget->x_04 = lbl_80349778;
                    widget->y_08 = lbl_8034977C;
                    panel_record_start_two_axis(widget, 8, -1, lbl_80349778, lbl_80349778);
                    panel_record_set_animation_state(widget, 0xF, 0x3C);
                    fn_800E4644_push_event(6, 0x3F);
                    fn_800E4644_push_event(0xB, 0x44);
                    battle_results_state->state_04 = 0xC;
                    battle_results_state->mode_38[0] = 3;
                    battle_results_state->mode_38[1] = 3;
                    battle_results_state->mode_38[2] = 3;
                    battle_results_state->mode_38[3] = 3;
                } else {
                    battle_results_state->state_04 = 0xD;
                    battle_results_state->timer_40 = 0;
                }
            }
        }
        break;
    case 11:
        if (pad_record_table[0]->pressed_08 & 0x100) {
            fn_800E4644_clear_widgets();
            fn_800E4644_clear_events();
        }
        if (fn_800E4644_count_busy() == 0) {
            if (fn_800E4644_count_learned() != 0) {
                battle_results_state->state_04 = 0xB;
                battle_results_update_member_panels(6, 8, 0x3C);
            } else {
                if (fn_800E4644_any_member(battle_results_state)) {
                    widget = &battle_results_state->widgets_580[21];
                    widget->x_04 = lbl_80349778;
                    widget->y_08 = lbl_8034977C;
                    panel_record_start_two_axis(widget, 8, -1, lbl_80349778, lbl_80349778);
                    panel_record_set_animation_state(widget, 0xF, 0x3C);
                    fn_800E4644_push_event(6, 0x3F);
                    fn_800E4644_push_event(0xB, 0x44);
                    battle_results_state->state_04 = 0xC;
                    battle_results_state->mode_38[0] = 3;
                    battle_results_state->mode_38[1] = 3;
                    battle_results_state->mode_38[2] = 3;
                    battle_results_state->mode_38[3] = 3;
                } else {
                    battle_results_state->state_04 = 0xD;
                    battle_results_state->timer_40 = 0;
                }
                battle_results_state->done_08 = 0;
            }
        }
        break;
    case 12:
        if (pad_record_table[0]->pressed_08 & 0x100) {
            fn_800E4644_clear_widgets();
            fn_800E4644_clear_status_widgets();
            fn_800E4644_clear_events();
        }
        if (panel_record_is_animating(&battle_results_state->widgets_580[21]) == 0) {
            battle_results_state->state_04 = 0xD;
            battle_results_state->timer_40 = 0;
        }
        break;
    case 13:
        if (pad_record_table[0]->pressed_08 & 0x100) {
            s16 delay;

            fn_800E4644_close_summary();
            fn_800E4644_close_title();
            for (i = 0; i < battle_results_state->count_0c; i++) {
                widget = &battle_results_state->widgets_580[i];
                widget->x_04 = lbl_80349778;
                widget->y_08 = lbl_80349778;
                panel_record_start_two_axis(widget, 6, -1, lbl_80349780, lbl_80349778);
                delay = i + 1;
                panel_record_set_animation_state(widget, 0xF, delay);
                fn_800E4644_push_event(4, i + 7);
                if (battle_results_state->slots_2c8[i].shown_02[battle_results_state->slots_2c8[i].current_00] != 0) {
                    fn_800E4644_close_slot(i, delay);
                }
            }
            battle_results_state->mode_38[0] = 2;
            battle_results_state->mode_38[1] = 2;
            battle_results_state->mode_38[2] = 2;
            battle_results_state->mode_38[3] = 2;
            battle_results_state->state_04 = 0xE;
            battle_results_state->timer_40 = 0;
        } else {
            battle_results_state->timer_40++;
        }
        break;
    case 14:
        if (pad_record_table[0]->pressed_08 & 0x100) {
            battle_results_state->timer_40 = 0x28;
        }
        if (battle_results_state->timer_40 >= 0x12) {
            battle_results_run_state = 2;
            battle_results_state->fade_4c = lbl_80349778;
        }
        if (battle_results_state->timer_40 >= 8 && battle_results_state->fade_4c > lbl_80349778) {
            battle_results_state->fade_4c -= lbl_80349790;
        }
        battle_results_state->timer_40++;
        break;
    }
    if (battle_results_state->fade_4c > 1.0f) {
        battle_results_state->fade_4c = 1.0f;
    }
    battle_results_draw_parchment(battle_results_state->value_48);
    battle_results_draw_number_panel(battle_results_state->exp_10, battle_results_state->gold_14, battle_results_state->shown_24);
    battle_results_draw_level_rows();
    battle_results_draw_party_panel();
    battle_results_advance_level_up_queue();
    battle_results_draw_member_rows();
    battle_results_draw_level_rows();
    battle_results_sounds_step();
}
