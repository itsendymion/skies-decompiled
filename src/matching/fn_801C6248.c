typedef int s32;

typedef struct LoaderStepAllEntry {
    s32 state;
    char pad_04[0x80];
    struct LoaderStepAllEntry *next_84;
} LoaderStepAllEntry;

extern LoaderStepAllEntry *loader_list;

void loader_step_aklz(LoaderStepAllEntry *entry);

#pragma optimize_for_size on
/*
 * Steps every active file loader (loader_step_aklz) and unlinks those that reach
 * state 4 (done) from the list loader_list; the argument is unused.
 */
void loader_step_all(s32 arg0) {
    LoaderStepAllEntry *entry;
    LoaderStepAllEntry *scan;
    LoaderStepAllEntry *next;

    entry = loader_list;
    while (entry != 0) {
        loader_step_aklz(entry);
        if (entry->state == 4) {
            scan = loader_list;
            if (scan != 0) {
                if (scan == entry) {
                    loader_list = scan->next_84;
                } else {
                    do {
                        next = scan->next_84;
                        if (next == entry) {
                            scan->next_84 = entry->next_84;
                            break;
                        }
                        scan = next;
                    } while (next != 0);
                }
            }
        }
        entry = entry->next_84;
    }
}
#pragma optimize_for_size reset
