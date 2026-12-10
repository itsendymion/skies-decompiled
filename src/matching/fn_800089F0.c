typedef signed short s16;

typedef struct {
    s16 unk0;
    char pad2[0xA];
    s16* points;
} MatchEntry;

extern int battle_kind_sub_match(s16 arg0, s16 arg1, s16 arg2, s16 arg3);

/* Finds the next run of entries matching key pair (arg1, arg2) from
   `start`: sets *first and *second and returns the index after the run,
   or 0 when no match is found. */
int battle_match_find_next_run(MatchEntry* entries, s16 arg1, s16 arg2, s16* first, s16* second, int start) {
    MatchEntry* entry = &entries[(s16)start];
    int found = 0;
    int index = start;

    *first = start;

    while (1) {
        if (entry->unk0 < 0) {
            *second = index;
            break;
        }

        if (battle_kind_sub_match(entry->points[0], entry->points[2], arg1, arg2) != 0) {
            if (found == 0) {
                *first = index;
                found = 1;
            }
        } else if (found == 1) {
            *second = index;
            return index;
        }

        entry++;
        index++;
    }

    return found ? index : 0;
}
