typedef signed short s16;
typedef signed int s32;

typedef struct EncounterFilesReleaseState {
    s16 count_0;
    char pad_02[0x402];
    void *owned_404[32];
    void *pending_484[32];
} EncounterFilesReleaseState;

typedef struct CleanupLoop {
    s32 index;
    EncounterFilesReleaseState *entry;
} CleanupLoop;

extern EncounterFilesReleaseState battle_stage_files;
extern int worldmap_zone_found;
extern void *encounter_enemies_file;
extern void *encounter_rates_file;
extern int encounter_scheduler_state;
extern void *encounter_data;
extern char encounter_data_copy[];

extern void arena_free_list0_clone(void *object);
extern void file_request_cancel_owner(void *operation);
extern void words_copy_block(void *destination, void *source, unsigned int size);

void encounter_files_release(void) {
    EncounterFilesReleaseState *state;
    CleanupLoop loop;
    void *empty = 0;

    if (encounter_scheduler_state != 0) {
        if (encounter_scheduler_state != 0) {
            state = &battle_stage_files;
            loop.index = 0;
            loop.entry = state;
            while (loop.index < state->count_0) {
                if (loop.entry->owned_404[0] != 0) {
                    arena_free_list0_clone(loop.entry->owned_404[0]);
                    loop.entry->owned_404[0] = empty;
                } else {
                    file_request_cancel_owner(loop.entry->pending_484[0]);
                }
                loop.entry = (EncounterFilesReleaseState *)((char *)loop.entry + 4);
                loop.index++;
            }
        }
    }

    if (encounter_enemies_file != 0 && encounter_data != 0) {
        words_copy_block(encounter_data_copy, encounter_data, 0x2000);
        encounter_data = encounter_data_copy;
    }
    if (encounter_enemies_file != 0) {
        arena_free_list0_clone(encounter_enemies_file);
    }
    if (encounter_enemies_file != 0) {
        arena_free_list0_clone(encounter_rates_file);
    }

    encounter_rates_file = 0;
    encounter_enemies_file = 0;
    worldmap_zone_found = 0;
}
