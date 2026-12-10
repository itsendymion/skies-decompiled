typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn80015CFCEntry {
    signed char *name_00;
    u32 type_04;
    u32 flags_08;
} Fn80015CFCEntry;

typedef struct Fn80015CFCList {
    Fn80015CFCEntry *entries_00;
    u32 count_04;
} Fn80015CFCList;

s16 battle_texture_find_tk_or_tx(Fn80015CFCList *list)
{
    s16 index;

    for (index = 0; index < list->count_04; index++) {
        signed char *name = list->entries_00[index].name_00;

        if ((name[0] == 't' || name[0] == 'T') &&
            (name[1] == 'k' || name[1] == 'K' ||
             name[1] == 'x' || name[1] == 'X')) {
            return index;
        }
    }

    return -1;
}
