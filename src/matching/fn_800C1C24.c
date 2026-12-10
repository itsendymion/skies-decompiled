typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct LoaderState {
    s16 count;
    u8 pad_002[0x402];
    void *owned[32];
    void *pending[32];
} LoaderState;

typedef struct RouteState {
    u8 pad_00[4];
    s32 route_id;
    u8 pad_08[0xC];
} RouteState;

typedef struct RuntimeFlags {
    u8 pad_00[0x80];
    u32 flags_80;
    u32 flags_84;
    u32 flags_88;
} RuntimeFlags;

typedef struct RouteChoice {
    u16 id;
    u16 weight;
} RouteChoice;

typedef struct RouteRecord {
    u16 count;
    u16 threshold;
    RouteChoice choices[32];
} RouteRecord;

typedef struct RouteGate {
    s32 blocked;
    s32 mode_or_override;
    s32 mode;
} RouteGate;

extern LoaderState battle_stage_files;
extern s16 battle_setup[];
extern RouteState party_route;
extern RuntimeFlags event_flag_bits;
extern u8 script_byte_variables[];
extern u8 party_derived_stats[];

extern s32 forced_battle_index;
extern s32 forced_battle_event;
extern s32 forced_battle_setup_event;
extern u32 forced_battle_pending;
extern s32 encounter_scheduler_state;
extern s32 field_menu_open;
extern s32 player_script_held;
extern u16 floor_encounter_zone;
extern f32 encounter_move_amount;
extern s32 encounter_gate;
extern s32 player_input_diverted;
extern void *player_actor;
extern s32 player_footprint_points;
extern s32 fade_overlay_shown;
extern u8 *encounter_rates_block;

extern s32 worldmap_zone_found;
extern s32 worldmap_encounter_zone;
extern u16 encounter_picked_zone;
extern f32 encounter_meter;
extern s32 encounter_step_count;


extern void arena_free_list0_clone(void *resource);
extern void file_request_cancel_owner(void *pending);
extern s32 file_request_is_complete(void *pending);
extern void *file_request_take_result(void *pending);
extern void arena_move_to_list(s32 mode, void *resource);
extern s32 model_load_background_flag(void);
extern s32 player_action_class(void);
extern s32 resource_group_ids_all_status_one(s32 id);
extern u32 game_rand(void);
extern s32 encounter_pick_entry(void);
extern void battle_shared_state_init_for_index(s16 route);

static inline void release_loader_entries(void) {
    s32 index;

    if (encounter_scheduler_state != 0) {
        for (index = 0; index < battle_stage_files.count; index++) {
            if (battle_stage_files.owned[index] != 0) {
                arena_free_list0_clone(battle_stage_files.owned[index]);
                battle_stage_files.owned[index] = 0;
            } else {
                file_request_cancel_owner(battle_stage_files.pending[index]);
            }
        }
    }
}

static inline s32 poll_loader_entries(void) {
    s32 index;
    s32 all_ready;

    all_ready = 1;
    for (index = 0; index < battle_stage_files.count; index++) {
        if (battle_stage_files.owned[index] == 0) {
            if (file_request_is_complete(battle_stage_files.pending[index]) == 1) {
                battle_stage_files.owned[index] =
                    file_request_take_result(battle_stage_files.pending[index]);
            } else {
                all_ready = 0;
            }
        }
    }
    return all_ready;
}

static inline void bind_loader_entries(void) {
    s32 index;

    for (index = 0; index < battle_stage_files.count; index++) {
        if (battle_stage_files.owned[index] != 0) {
            arena_move_to_list(2, battle_stage_files.owned[index]);
        }
    }
}

#pragma fp_contract on
s32 encounter_scheduler_step(void) {
    s32 index;
    u16 route;
    s16 selected;
    RouteRecord *records;
    s8 *config;
    s16 *selection;
    s32 result;
    s32 found;
    s32 previous_route;

    if (forced_battle_pending == 1) {
        forced_battle_pending = 0;
        if (encounter_scheduler_state != 0) {
            release_loader_entries();
        }

        encounter_scheduler_state = 0;
        encounter_step_count = 0;
        encounter_meter = 0.0f;
        previous_route = (u32)forced_battle_setup_event != 0 ? forced_battle_event : -1;
        forced_battle_setup_event = previous_route;
        battle_setup[0] = (s16)previous_route;
        battle_setup[1] = (s16)forced_battle_event;
        battle_setup[2] = (s16)forced_battle_index;
        battle_shared_state_init_for_index((s16)forced_battle_index);
        return forced_battle_setup_event == -1 ? 1 : 2;
    }

    if (player_script_held == 1 ||
        (event_flag_bits.flags_80 & 2) != 0 ||
        (event_flag_bits.flags_88 & 0x80) != 0) {
        if (encounter_scheduler_state != 0) {
            release_loader_entries();
            encounter_scheduler_state = 0;
            encounter_step_count = 0;
            encounter_meter = 0.0f;
        }
        event_flag_bits.flags_88 &= ~0x80U;
        return 0;
    }

    if (player_actor == 0) {
        return 0;
    }
    if (field_menu_open == 1) {
        return 0;
    }
    {
        RouteGate gate;

        gate.blocked = 1;
        gate.mode_or_override = gate.blocked;
        gate.mode = gate.blocked;

        if (player_input_diverted != 1 && (event_flag_bits.flags_84 & 0x80000000) == 0) {
            gate.mode = 0;
        }
        if (gate.mode == 0 && encounter_gate != -1) {
            gate.mode_or_override = 0;
        }
        if (gate.mode_or_override == 0 && fade_overlay_shown != 1) {
            gate.blocked = 0;
        }
        if (gate.blocked != 0) {
            return 0;
        }
    }
    if (model_load_background_flag() == 1) {
        return 0;
    }

    if (party_route.route_id == 0x63) {
        if (worldmap_zone_found == 0) {
            return 0;
        }
        if (encounter_pick_entry() == 1) {
            release_loader_entries();
            encounter_scheduler_state = 0;
            encounter_step_count = 0;
            encounter_meter = 0.0f;
        }
    }

    if (encounter_rates_block == 0) {
        return 0;
    }
    if (player_footprint_points != 1 && player_action_class() != 0) {
        encounter_move_amount = 0.0f;
        return 0;
    }

    route = party_route.route_id != 0x63 ? floor_encounter_zone : (u16)worldmap_encounter_zone;
    result = 0;

    switch (encounter_scheduler_state) {
    case 0: {
        f32 threshold;
        f32 progress_random;

        if (route < 1 || route > 8) {
            break;
        }
        if (encounter_move_amount == 0.0f) {
            break;
        }

        records = (RouteRecord *)encounter_rates_block;
        encounter_step_count = (s32)((u32)encounter_step_count + 1U);
        encounter_move_amount = 0.0f;
        threshold = ((f32)encounter_step_count - 30.0f) *
                    ((f32)records[route - 1].threshold /
                     14400.0f);
        if (*(s8 *)(party_derived_stats + 0x2D9) != -1) {
            threshold *= (f32)*(s8 *)(party_derived_stats + 0x2D9) /
                         50.0f;
        }
        if (threshold < 0.0f) {
            threshold = 0.0f;
        }
        threshold *= 0.5f;

        progress_random = 100.0f *
                              ((1.0f / 32768.0f) * (f32)(s32)game_rand()) -
                          50.0f;
        if (progress_random < 0.0f) {
            progress_random = 100.0f + progress_random;
        }
        if (encounter_step_count >= 0x1E0) {
            progress_random /= (f32)(((s32)((u32)encounter_step_count * 6U)) / 0x1E0);
        }
        encounter_meter += progress_random;
        if (progress_random >= threshold) {
            break;
        }

        encounter_picked_zone = 0;
        if (records[route - 1].count == 0) {
            break;
        }
        config = (s8 *)script_byte_variables;
        selected = (s16)records[route - 1].count;
        selection = battle_setup;
        do {
            f32 remaining;

            found = 0;
            index = 0;
            remaining = 100.0f;
            while (remaining > 0.0f && index < 32) {
                s32 config_level;

                if ((f32)records[route - 1].choices[index].weight >=
                    remaining *
                        ((1.0f / 32768.0f) * (f32)(s32)game_rand())) {
                    config_level = config[6];
                    if (party_route.route_id != 0x63 ||
                        config_level > 4 ||
                        resource_group_ids_all_status_one(records[route - 1].choices[index].id) != 0) {
                        battle_setup[0] = -1;
                        selection[2] = selected;
                        selection[1] = records[route - 1].choices[index].id;
                        found = 1;
                        battle_shared_state_init_for_index(selected);
                        encounter_picked_zone = route;
                        result = 1;
                        encounter_step_count = 0;
                        battle_stage_files.count = 0;
                        break;
                    }
                }
                remaining -= (f32)records[route - 1].choices[index].weight;
                index++;
            }
        } while (found == 0);
        break;
    }
    case 10: {
        encounter_meter = 100.0f;
        if (route == 0) {
            break;
        }
        if (route != encounter_picked_zone) {
            release_loader_entries();
            encounter_scheduler_state = 0;
            break;
        }

        if (poll_loader_entries() == 1) {
            bind_loader_entries();
            encounter_scheduler_state = 0;
            result = 1;
        }
        break;
    }
    }
    return result;
}
#pragma fp_contract reset
