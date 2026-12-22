typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct EncounterFilesLoadState {
    char pad_00[4];
    s32 route_id_04;
    s8 route_letter_08;
    char pad_09[0x7F];
    s32 flags_88;
} EncounterFilesLoadState;

typedef struct EncounterFilesLoadFlags {
    char pad_00[0x88];
    s32 flags_88;
} EncounterFilesLoadFlags;

extern EncounterFilesLoadState party_route;
extern EncounterFilesLoadFlags event_flag_bits;
extern char encounter_file_strings[];
extern char *field_directory;
extern const float lbl_80348FF8;

extern void *encounter_rates_file;
extern void *encounter_enemies_file;
extern void *encounter_rates_block;
extern void *encounter_data;
extern u32 worldmap_zone_found;
extern u32 encounter_step_count;
extern u32 forced_battle_pending;
extern u32 forced_battle_transition;
extern u32 encounter_scheduler_state;
extern float encounter_meter;

extern int file_exists_on_disc(char *path);
extern void *file_load_whole(char *path);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern void debug_print_compiled_out(const char *format, ...);

void encounter_files_load(void) {
    char first[0x40];
    char second[0x40];
    char *strings = encounter_file_strings;
    EncounterFilesLoadState *state = &party_route;

    encounter_rates_block = 0;
    encounter_rates_file = 0;
    encounter_data = 0;
    encounter_enemies_file = 0;

    if (state->route_id_04 != 0x63) {
        fn_8025CB24(first, strings + 0x20, field_directory,
                    state->route_id_04, state->route_letter_08);
        fn_8025CB24(second, strings + 0x30, field_directory,
                    state->route_id_04, state->route_letter_08);
    } else {
        fn_8025CB24(first, strings + 0x44, field_directory);
        fn_8025CB24(second, strings + 0x54,
                    field_directory, state->route_id_04);
    }

    if (file_exists_on_disc(first) == 1) {
        if (file_exists_on_disc(second) == 0) {
            debug_print_compiled_out(strings + 0x64, second);
        }
        encounter_rates_file = file_load_whole(first);
        encounter_enemies_file = file_load_whole(second);

        if (state->route_id_04 != 0x63) {
            encounter_data = encounter_enemies_file;
            encounter_rates_block = encounter_rates_file;
        }
    } else {
        if (file_exists_on_disc(second) == 1) {
            debug_print_compiled_out(strings + 0x80, first);
        }
    }

    worldmap_zone_found = 0;
    encounter_step_count = 0;
    forced_battle_pending = 0;
    encounter_scheduler_state = 0;
    forced_battle_transition = (u32)-1;
    encounter_meter = lbl_80348FF8;
    event_flag_bits.flags_88 &= ~(1 << 7);
}
