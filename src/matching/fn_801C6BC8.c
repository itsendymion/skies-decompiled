typedef int s32;

typedef struct LoaderStartSteppedEntry {
    s32 state;
    char pad_04[0x80];
    struct LoaderStartSteppedEntry *next_84;
} LoaderStartSteppedEntry;

typedef struct EntryStateSnapshot {
    s32 initial;
} EntryStateSnapshot;

__declspec(section ".sdata2") extern const char loader_source_name[];
extern const char loader_state_message[];
extern LoaderStartSteppedEntry *loader_list;
extern void boot_report_fatal_error(const char *file, s32 line, const char *message, ...);

#pragma optimize_for_size on
s32 loader_start_stepped(LoaderStartSteppedEntry *entry) {
    LoaderStartSteppedEntry *current;
    EntryStateSnapshot state;

    state.initial = entry->state;
    if (state.initial == 4 || state.initial == 0) {
        return state.initial;
    }

    if (entry->state == 1) {
        entry->state = 0;
        boot_report_fatal_error(loader_source_name, 0x285, loader_state_message);
    }

    if (entry->state == 2) {
        entry->state = 3;
        if ((current = loader_list) == 0) {
            loader_list = entry;
        } else {
            while (current->next_84 != 0) {
                if (current == entry) {
                    goto done;
                }
                current = current->next_84;
            }
            current->next_84 = entry;
        }
    }

done:
    return entry->state;
}
#pragma optimize_for_size reset
