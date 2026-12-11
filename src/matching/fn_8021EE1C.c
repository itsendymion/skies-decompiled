typedef unsigned char u8;

typedef struct {
    const signed char *name_00;
    u8 pad_04[8];
} StatusWindowFindTextureByPrefixEntry;

typedef struct {
    StatusWindowFindTextureByPrefixEntry *entries_00;
    unsigned int count_04;
} StatusWindowFindTextureByPrefixTable;

extern unsigned long strlen(const char *string);

int status_window_find_texture_by_prefix(StatusWindowFindTextureByPrefixTable *table, const signed char *name)
{
    short character_index;
    short name_length;
    unsigned int entry_index;

    if (table == 0 || table->entries_00 == 0 || table->count_04 == 0) {
        return -1;
    }

    name_length = strlen((const char *)name);
    for (entry_index = 0; entry_index < table->count_04; entry_index++) {
        const signed char *entry_name;

        character_index = 0;
        entry_name = table->entries_00[entry_index].name_00;

        while (character_index < name_length) {
            if (entry_name[character_index] != name[character_index]) {
                break;
            }
            character_index++;
        }

        if (character_index == name_length) {
            return entry_index;
        }
    }

    return -1;
}
