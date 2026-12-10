typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct TimelineSource {
    u8 pad_00[0x20];
    u32 resource_20;
} TimelineSource;

typedef struct TransitionEntry {
    s32 words[7];
} TransitionEntry;

typedef struct TransitionState {
    s32 enabled_00;
    s32 enabled_04;
    s32 state_08;
    u8 pad_0C[8];
    TransitionEntry entries[4];
} TransitionState;

typedef struct TransitionOwner {
    u8 pad_00[0x1E4];
    TransitionState *transition_1E4;
} TransitionOwner;

typedef struct TransitionObject {
    u8 pad_00[0x24];
    TransitionOwner *owner_24;
} TransitionObject;

typedef struct TransitionConfig {
    s16 state_00;
    s16 flag_02;
    u8 pad_04[0x8C];
} TransitionConfig;

extern TimelineSource *ship_route_entry;
extern s32 ship_transition_result;
extern s32 ship_enemy_side_index;
extern s32 ship_party_side_index;
extern s32 ship_acting_side;
extern void *ship_side_aux_blocks[2];
extern s8 *ship_battle_table;
extern s32 ship_route_entry_index;
extern u8 script_byte_variables[];
extern TransitionConfig ship_side_entries[2];
extern char ship_transition_error[];

extern TransitionObject *field_record_spawned_object(u32 resource);
extern void debug_print_compiled_out(const char *format, ...);
extern u8 *ship_party_record(void);
extern void ship_status_gauge_set_maximum(s32 value);
extern void ship_status_gauge_set_current(s32 value);
extern void ship_status_gauge_set_target(s32 value);
extern void ship_status_gauge_start_animation(void);
extern s32 ship_status_gauge_get_mode(void);
extern void ship_status_hud_set_hide(s32 value);
extern void ship_command_packet_decode(void *model, TransitionConfig *config);
extern void ship_command_summary_from_list(void *model, TransitionConfig *config);

static inline s32 primary_code(s32 index, s32 selector)
{
    if (selector == 0) {
        return ship_battle_table[index * 0x3E + 0x3F];
    }
    return ship_battle_table[index * 0x3E + 0x57];
}

static inline s32 secondary_code(s32 index, s32 selector)
{
    if (selector == 0) {
        return ship_battle_table[index * 0x3E + 0x3A];
    }
    return ship_battle_table[index * 0x3E + 0x52];
}

static inline s32 selected_value(s32 index, s32 selector)
{
    if (selector == 0) {
        s8 *record = ship_battle_table;
        record += index * 0x3E;
        return *(s16 *)(record + 0x40);
    }
    {
        s8 *record = ship_battle_table;
        record += index * 0x3E;
        return *(s16 *)(record + 0x58);
    }
}

static inline void prepare_transition(s32 *result)
{
    s32 first;
    s32 second;
    s8 *record;

    ship_status_gauge_set_maximum(*(s16 *)(ship_party_record() + 6));
    record = ship_battle_table;
    record += ship_route_entry_index * 0x3E;
    first = *(s16 *)(record + 0x4A);
    ship_status_gauge_set_current(first);
    record = ship_battle_table;
    record += ship_route_entry_index * 0x90;
    second = *(s16 *)(record + 0x126);
    ship_status_gauge_set_target(first + second);
    if (second != 0 || secondary_code(ship_route_entry_index, ship_party_side_index) == 6) {
        ship_status_gauge_start_animation();
        ship_status_hud_set_hide(0);
        *result = 1;
    } else {
        *result = 0;
    }
}

static inline void update_detailed_ui(s32 index, s32 selector, s32 expected_side)
{
    if (primary_code(index, selector) == 3 &&
        secondary_code(index, selector) == 4) {
        script_byte_variables[0x10C] = (u8)selected_value(index, selector);
        if (ship_acting_side == expected_side) {
            script_byte_variables[0x10A] = 1;
        } else {
            script_byte_variables[0x10A] = 3;
        }
    }
}


void ship_command_transition_step(s32 mode)
{
    s32 active;
    s32 i;
    s32 j;

    switch (mode) {
    case 1: {
        TransitionObject *objects[2];
        TransitionState *states[2];

        ship_transition_result = 0;
        script_byte_variables[0x109] = 0;
        objects[0] = field_record_spawned_object(ship_route_entry->resource_20);
        if (objects[0] == 0) {
            debug_print_compiled_out(ship_transition_error, ship_route_entry->resource_20);
        }
        states[0] = objects[0]->owner_24->transition_1E4;
        objects[1] = field_record_spawned_object(0);
        if (objects[1] == 0) {
            debug_print_compiled_out(ship_transition_error, 0);
        }
        states[1] = objects[1]->owner_24->transition_1E4;

        for (i = 0; i < 2; i++) {
            states[i]->enabled_00 = 1;
            states[i]->enabled_04 = 1;
            states[i]->state_08 = 0;
            for (j = 0; j < 4; j++) {
                states[i]->entries[j].words[0] = 0;
                states[i]->entries[j].words[2] = 0;
                states[i]->entries[j].words[1] = 0;
                states[i]->entries[j].words[3] = 0;
                states[i]->entries[j].words[4] = 0;
                states[i]->entries[j].words[5] = 0;
                states[i]->entries[j].words[6] = 0;
            }
        }
        break;
    }

    case 2: {
        s32 result;

        if (ship_acting_side == 0) {
            if (ship_side_entries[ship_acting_side].flag_02 == 0 &&
                secondary_code(ship_route_entry_index, ship_party_side_index) != 6) {
                result = 0;
            } else {
                prepare_transition(&result);
            }
            ship_transition_result = result;
            script_byte_variables[0x109] = 1;
        } else {
            script_byte_variables[0x109] = 3;
        }

        update_detailed_ui(ship_route_entry_index, ship_party_side_index, 0);
        ship_command_packet_decode(ship_side_aux_blocks[0], &ship_side_entries[0]);
        break;
    }

    case 3:
        if (ship_acting_side == 0) {
            script_byte_variables[0x109] = 2;
        } else {
            script_byte_variables[0x109] = 4;
        }
        if (primary_code(ship_route_entry_index, ship_party_side_index) == 3 &&
            secondary_code(ship_route_entry_index, ship_party_side_index) == 4) {
            if (ship_acting_side == 0) {
                script_byte_variables[0x10A] = 2;
            } else {
                script_byte_variables[0x10A] = 4;
            }
        }
        ship_command_summary_from_list(ship_side_aux_blocks[0], &ship_side_entries[0]);
        break;

    case 4: {
        s32 result;

        if (ship_acting_side == 1) {
            if (ship_side_entries[ship_acting_side].flag_02 == 0 &&
                secondary_code(ship_route_entry_index, ship_party_side_index) != 6) {
                result = 0;
            } else {
                prepare_transition(&result);
            }
            ship_transition_result = result;
            script_byte_variables[0x109] = 1;
        } else {
            script_byte_variables[0x109] = 3;
        }

        update_detailed_ui(ship_route_entry_index, ship_enemy_side_index, 1);
        ship_command_packet_decode(ship_side_aux_blocks[1], &ship_side_entries[1]);
        break;
    }

    case 5:
        if (ship_acting_side == 1) {
            script_byte_variables[0x109] = 2;
        } else {
            script_byte_variables[0x109] = 4;
        }
        if (primary_code(ship_route_entry_index, ship_enemy_side_index) == 3 &&
            secondary_code(ship_route_entry_index, ship_enemy_side_index) == 4) {
            if (ship_acting_side == 1) {
                script_byte_variables[0x10A] = 2;
            } else {
                script_byte_variables[0x10A] = 4;
            }
        }
        ship_command_summary_from_list(ship_side_aux_blocks[1], &ship_side_entries[1]);
        break;
    }

    if (ship_transition_result == 1) {
        active = ship_status_gauge_get_mode();
        if (active == 0) {
            ship_status_hud_set_hide(1);
        }
        ship_transition_result = active;
    }
}
