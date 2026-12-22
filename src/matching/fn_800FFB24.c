typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ControllerState {
    u8 pad_00[8];
    u32 buttons_08;
} ControllerState;

typedef struct RouteWarpMenuState {
    s32 previous_route_id_00;
    s32 route_id_04;
    u8 route_letter_08;
} RouteWarpMenuState;

typedef struct RouteInput {
    s8 letter_down_00;
    s8 letter_up_01;
    s8 route_down_02;
    s8 route_up_03;
    s8 pad_04;
    s8 route_page_down_05;
    s8 route_page_up_06;
    s8 pad_07[5];
} RouteInput;

typedef struct RouteRecord {
    u8 pad_00[0x24];
    s32 value_24;
    u8 pad_28[0x34];
} RouteRecord;

typedef struct ChannelResetLoop {
    s32 channel;
    RouteRecord *record;
} ChannelResetLoop;

typedef struct RouteLookup {
    s16 route_id_00;
    s8 route_letter_02;
    u8 pad_03;
    u32 value_04;
} RouteLookup;

extern ControllerState *pad_record_table[];
extern RouteInput pad_button_hold_frames[];
extern RouteWarpMenuState party_route;
extern u32 event_flag_bits[];
extern RouteRecord game_progress[];
extern RouteLookup route_names[];
extern s32 active_pad_index;
extern s32 field_directory;
extern s32 player_ship_placed;
extern char party_member_join_message[];

extern void fn_8025CB24(char *dst, char *format, ...);
extern s32 file_exists_on_disc(char *text);
extern void sound_bank_load_and_wait(char *text);
extern void party_add_member_with_defaults(s32 index);
extern void party_add_member(s32 index);
extern void party_member_rebuild_growth(s32 index);
extern void party_refresh_summary(void);
extern void sound_effect_play(s32 arg0, s32 arg1, s32 arg2);
extern void debug_text_set_glyph_size(s32 value);
extern void debug_format_lines(s32 id, char *format, ...);
extern s16 warp_menu_entry_count(void);
extern void text_queue_at_position(s32 arg0, s32 arg1, char *text);

static inline u8 get_bit_flags(u32 bit)
{
    return (event_flag_bits[bit >> 5] & (1U << (bit & 31))) != 0;
}

s32 route_warp_menu(void) {
    char text[0x40];
    s32 i;
    s32 found;
    s32 bit_index;
    s32 active_count;
    s16 lookup_count;
    s32 route_letter;
    s32 route_id;
    s32 lookup_index;
    u32 bit;
    u32 bit_flags;
    ControllerState *controller;
    RouteLookup *lookup;
    RouteLookup *match;
    char *messages = party_member_join_message;
    ChannelResetLoop reset;

    controller = pad_record_table[active_pad_index];
    if ((controller->buttons_08 & 0x1000) != 0) {
        fn_8025CB24(text, messages + 0x5C, field_directory,
                    party_route.route_id_04, *(s8 *)&party_route.route_letter_08);
        if (file_exists_on_disc(text) != 1) {
            found = 0;
        } else {
            fn_8025CB24(text, messages + 0x6C, field_directory,
                        party_route.route_id_04, *(s8 *)&party_route.route_letter_08);
            if (file_exists_on_disc(text) != 1) {
                found = 0;
            } else {
                found = 1;
            }
        }

        if (found == 1) {
            if (party_route.route_id_04 >= 500 && party_route.route_id_04 < 600) {
                sound_bank_load_and_wait(messages + 0x7C);
            }

            active_count = 0;
            for (bit_index = 0; bit_index < 6; bit_index++) {
                bit = (u32)(bit_index + 0x408);
                bit_flags = get_bit_flags(bit);
                if ((bit_flags & 1U) != 0) {
                    active_count++;
                }
            }

            if (active_count == 0) {
                if (((event_flag_bits[0x20] >> 8) & 1) == 0) {
                    if ((event_flag_bits[0x20] & 4) == 0) {
                        party_add_member_with_defaults(0);
                    } else {
                        party_add_member(0);
                    }
                    event_flag_bits[0x20] |= 0x100;
                    event_flag_bits[0x20] |= 4;
                }
                if (((event_flag_bits[0x20] >> 9) & 1) == 0) {
                    if ((event_flag_bits[0x20] & 8) == 0) {
                        party_add_member_with_defaults(1);
                    } else {
                        party_add_member(1);
                    }
                    event_flag_bits[0x20] |= 0x200;
                    event_flag_bits[0x20] |= 8;
                }
                if (((event_flag_bits[0x20] >> 10) & 1) == 0) {
                    if ((event_flag_bits[0x20] & 0x10) == 0) {
                        party_add_member_with_defaults(2);
                    } else {
                        party_add_member(2);
                    }
                    event_flag_bits[0x20] |= 0x400;
                    event_flag_bits[0x20] |= 0x10;
                }

                reset.record = game_progress;
                for (reset.channel = 0; reset.channel < 3; reset.channel++) {
                    reset.record->value_24 = 500;
                    party_member_rebuild_growth(reset.channel);
                    reset.record++;
                }
                party_refresh_summary();
            }

            player_ship_placed = 1;
            sound_effect_play(0xE, 1, 2);
            return 1;
        }

        sound_effect_play(0xE, 1, 3);
    }

    party_route.previous_route_id_00 = party_route.route_id_04;
    controller = pad_record_table[active_pad_index];
    if ((controller->buttons_08 & 0x200) != 0) {
        party_route.route_id_04 = 0;
        party_route.route_letter_08 = 'a';
    }

    if ((controller->buttons_08 & 0x40) != 0 ||
        pad_button_hold_frames[active_pad_index].route_page_up_06 > 10) {
        party_route.route_id_04 += 100;
    }
    if ((controller->buttons_08 & 0x20) != 0 ||
        pad_button_hold_frames[active_pad_index].route_page_down_05 > 10) {
        party_route.route_id_04 -= 100;
    }
    if (pad_button_hold_frames[active_pad_index].route_up_03 > 25) {
        party_route.route_id_04 += 5;
    } else if ((controller->buttons_08 & 8) != 0 ||
               pad_button_hold_frames[active_pad_index].route_up_03 > 10) {
        party_route.route_id_04++;
    }
    if (pad_button_hold_frames[active_pad_index].route_down_02 > 25) {
        party_route.route_id_04 -= 5;
    } else if ((controller->buttons_08 & 4) != 0 ||
               pad_button_hold_frames[active_pad_index].route_down_02 > 10) {
        party_route.route_id_04--;
    }

    if (party_route.route_id_04 < 0) {
        party_route.route_id_04 += 600;
    } else if (party_route.route_id_04 > 599) {
        party_route.route_id_04 -= 599;
    }

    if ((s8)party_route.route_letter_08 < 'a' ||
        (s8)party_route.route_letter_08 > 'z') {
        party_route.route_letter_08 = 'a';
    }

    found = (s8)(party_route.route_letter_08 - 'a');
    if (pad_button_hold_frames[active_pad_index].letter_up_01 > 25) {
        found += 5;
    } else if ((controller->buttons_08 & 2) != 0 ||
               pad_button_hold_frames[active_pad_index].letter_up_01 > 10) {
        found++;
    }
    if (pad_button_hold_frames[active_pad_index].letter_down_00 > 25) {
        found -= 5;
    } else if ((controller->buttons_08 & 1) != 0 ||
               pad_button_hold_frames[active_pad_index].letter_down_00 > 10) {
        found--;
    }

    if ((s8)found < 0) {
        found = (s8)(found + 26);
    } else if ((s8)found > 25) {
        found = (s8)(found - 26);
    }
    party_route.route_letter_08 = (u8)(found + 'a');
    party_route.previous_route_id_00 = party_route.route_id_04;

    debug_text_set_glyph_size(0x10);
    debug_format_lines(0xA000A, messages + 0x90, party_route.route_id_04,
                *(s8 *)&party_route.route_letter_08);

    found = 0;
    lookup_count = warp_menu_entry_count();
    route_letter = (s8)party_route.route_letter_08;
    route_id = party_route.route_id_04;
    lookup = route_names;
    for (lookup_index = 0; (s16)lookup_index < lookup_count; lookup_index++) {
        match = &lookup[lookup_index];
        if (match->route_id_00 == route_id &&
            match->route_letter_02 == route_letter) {
            found = 1;
            break;
        }
    }

    if (found == 1) {
        text_queue_at_position(0xD8, 0x48, (char *)match->value_04);
    } else {
        text_queue_at_position(0xD8, 0x48, messages + 0xA4);
    }
    return 0;
}
