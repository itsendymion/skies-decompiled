typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn80015C30Entry {
    signed char *text;
    char pad_04[8];
} Fn80015C30Entry;

typedef struct Fn80015C30Table {
    Fn80015C30Entry *entries;
    u32 count;
} Fn80015C30Table;

extern unsigned int strlen(const signed char *text);

s16 battle_texture_find_by_prefix(Fn80015C30Table *table, signed char *text)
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
