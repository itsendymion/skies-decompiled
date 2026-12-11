typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleTextureFindByPrefixEntry {
    signed char *text;
    char pad_04[8];
} BattleTextureFindByPrefixEntry;

typedef struct BattleTextureFindByPrefixTable {
    BattleTextureFindByPrefixEntry *entries;
    u32 count;
} BattleTextureFindByPrefixTable;

extern unsigned int strlen(const signed char *text);

s16 battle_texture_find_by_prefix(BattleTextureFindByPrefixTable *table, signed char *text)
{
    s16 text_index;
    s16 text_length;
    s16 table_index;

    if (table == 0 || table->entries == 0) {
        return -1;
    }

    text_length = strlen(text);

    for (table_index = 0; table_index < table->count; table_index++) {
        signed char *candidate = table->entries[table_index].text;

        text_index = 0;
        while (text_index < text_length) {
            if (candidate[text_index] != text[text_index]) {
                break;
            }

            text_index++;
        }

        if (text_index == text_length) {
            return table_index;
        }
    }

    return -1;
}
