typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipCutInTimelineStepTimeline {
    u8 pad_00[0x4];
    s32 length_04;
    s32 start_08;
    s32 intro_0C;
    s32 first_10;
    s32 middle_14;
    s32 second_18;
} ShipCutInTimelineStepTimeline;

typedef struct ShipCutInTimelineStepSlot {
    s32 active_00;
    u8 pad_04[0x18];
} ShipCutInTimelineStepSlot;

typedef struct ShipCutInTimelineStepSide {
    u8 pad_00[0x28];
    ShipCutInTimelineStepSlot slots_28[4];
} ShipCutInTimelineStepSide;

typedef struct ShipCutInTimelineStepEntry {
    u8 pad_00[0xC];
    s32 busy_0C;
    u8 pad_10[0x80];
} ShipCutInTimelineStepEntry;

extern ShipCutInTimelineStepTimeline *ship_route_entry;
extern ShipCutInTimelineStepSide *ship_side_aux_blocks[2];
extern ShipCutInTimelineStepEntry ship_side_entries[2];
extern s32 ship_round_running;
extern s32 ship_cut_in_started;
extern s32 ship_crew_hit_applied;
extern s32 ship_name_rows_shown;
extern s32 ship_name_rows_revealed;
extern s32 ship_party_side_index;
extern s32 ship_enemy_side_index;
extern f32 ship_battle_clock_rate;
extern u32 event_flag_bits[];
extern u8 script_byte_variables[];
extern const f32 lbl_8034AA0C;
extern const f32 lbl_8034AA10;

extern void ship_battle_setup_sides(void);
extern void ship_battle_start_hook_empty(void);
extern s32 message_window_is_showing(void);
extern void ship_list_refresh_name_rows(s32 enable, s32 side, ShipCutInTimelineStepEntry *entry, s32 hurry);
extern void ship_crew_subtract_hit(s32 side);
extern void ship_side_apply_amount_and_status(s32 side);
extern void ship_display_slot_hide(s32 slot);

static inline s32 any_slot_active(ShipCutInTimelineStepSide *side)
{
    s32 active = 0;

    if (side->slots_28[0].active_00 != 0) {
        active = 1;
    } else if (side->slots_28[1].active_00 != 0) {
        active = 1;
    } else if (side->slots_28[2].active_00 != 0) {
        active = 1;
    } else if (side->slots_28[3].active_00 != 0) {
        active = 1;
    }
    return active;
}

/* Advances a two-sided battle cut-in timeline by frame and returns the phase
   entered on this frame (1 start, 2 intro, 3 first side, 4 middle, 5 second
   side, 0 otherwise). During each side's window it holds the cut-in for 60
   frames (hurrying after 30 frames, on any active slot or story bit 0 of word
   0x3A), and once the side finishes (near its end or when a slot or the story
   bit demands it) clears the bit, sets script_byte_variables[0x109] to 6/5 and calls
   ship_crew_subtract_hit once. */
s32 ship_cut_in_timeline_step(s32 frame)
{
    s32 phase = 0;

    if (frame >= ship_route_entry->start_08 && frame < ship_route_entry->intro_0C) {
        if (frame == ship_route_entry->start_08) {
            phase = 1;
        }
        if (ship_round_running == 1 && ship_cut_in_started == 0) {
            ship_battle_setup_sides();
            ship_cut_in_started = 1;
            ship_battle_start_hook_empty();
        }
    } else if (frame >= ship_route_entry->intro_0C && frame < ship_route_entry->first_10) {
        ship_crew_hit_applied = 0;
        ship_name_rows_shown = 0;
        ship_name_rows_revealed = 0;
        if (frame == ship_route_entry->intro_0C) {
            phase = 2;
        }
    } else if (frame >= ship_route_entry->first_10 && frame < ship_route_entry->middle_14) {
        if (frame >= ship_route_entry->first_10 && frame < ship_route_entry->first_10 + 60 && message_window_is_showing() != 1) {
            if (any_slot_active(ship_side_aux_blocks[1]) == 1 || (event_flag_bits[0x3A] & 1) ||
                frame >= ship_route_entry->first_10 + 30) {
                ship_name_rows_revealed = 1;
            }
            ship_list_refresh_name_rows(1, ship_party_side_index, &ship_side_entries[0], ship_name_rows_revealed);
            ship_name_rows_shown = 1;
        } else if (ship_name_rows_shown == 1) {
            ship_list_refresh_name_rows(0, ship_party_side_index, &ship_side_entries[0], 0);
            ship_name_rows_shown = 0;
        }
        if ((((f32)frame >= (f32)ship_route_entry->middle_14 - ship_battle_clock_rate - lbl_8034AA0C && ship_side_entries[0].busy_0C != 0) ||
             any_slot_active(ship_side_aux_blocks[0]) == 1 || (event_flag_bits[0x3A] & 1)) &&
            ship_crew_hit_applied == 0) {
            event_flag_bits[0x3A] &= 0xFFFFFFFE;
            if (ship_party_side_index == 0) {
                script_byte_variables[0x109] = 6;
            } else {
                script_byte_variables[0x109] = 5;
            }
            ship_crew_subtract_hit(ship_party_side_index);
            ship_crew_hit_applied = 1;
        }
        if (frame == ship_route_entry->first_10) {
            ship_side_apply_amount_and_status(ship_party_side_index);
        }
        if (frame == ship_route_entry->first_10) {
            phase = 3;
        }
    } else if (frame >= ship_route_entry->middle_14 && frame < ship_route_entry->second_18) {
        if (frame == ship_route_entry->second_18 - 1) {
            ship_display_slot_hide(0);
            ship_display_slot_hide(1);
        }
        ship_crew_hit_applied = 0;
        ship_name_rows_shown = 0;
        ship_name_rows_revealed = 0;
        if (frame == ship_route_entry->middle_14) {
            phase = 4;
        }
    } else if (frame >= ship_route_entry->second_18 &&
               frame < ship_route_entry->start_08 + ship_route_entry->length_04 - 2) {
        if (frame >= ship_route_entry->second_18 && frame < ship_route_entry->second_18 + 60 && message_window_is_showing() != 1) {
            if (any_slot_active(ship_side_aux_blocks[1]) == 1 || (event_flag_bits[0x3A] & 1) ||
                frame >= ship_route_entry->second_18 + 30) {
                ship_name_rows_revealed = 1;
            }
            ship_list_refresh_name_rows(1, ship_enemy_side_index, &ship_side_entries[1], ship_name_rows_revealed);
            ship_name_rows_shown = 1;
        } else if (ship_name_rows_shown == 1) {
            ship_list_refresh_name_rows(0, ship_enemy_side_index, &ship_side_entries[1], 0);
            ship_name_rows_shown = 0;
        }
        if ((((f32)frame >= (f32)(ship_route_entry->start_08 + ship_route_entry->length_04) - lbl_8034AA0C - ship_battle_clock_rate &&
              ship_side_entries[1].busy_0C != 0) ||
             any_slot_active(ship_side_aux_blocks[1]) == 1 || (event_flag_bits[0x3A] & 1)) &&
            ship_crew_hit_applied == 0) {
            event_flag_bits[0x3A] &= 0xFFFFFFFE;
            if (ship_enemy_side_index == 0) {
                script_byte_variables[0x109] = 6;
            } else {
                script_byte_variables[0x109] = 5;
            }
            ship_crew_subtract_hit(ship_enemy_side_index);
            ship_crew_hit_applied = 1;
        }
        if (frame == ship_route_entry->second_18) {
            ship_side_apply_amount_and_status(ship_enemy_side_index);
        }
        if (frame == ship_route_entry->second_18) {
            phase = 5;
        }
    } else if ((f32)frame == (f32)(ship_route_entry->start_08 + ship_route_entry->length_04) - lbl_8034AA10) {
        ship_cut_in_started = 0;
        phase = 0;
    }
    return phase;
}
