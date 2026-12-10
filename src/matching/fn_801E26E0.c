typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn801E26E0Glyph {
    u16 packed_00;
    u16 pad_02;
    void *bitmap_04;
} Fn801E26E0Glyph;

typedef struct Fn801E26E0Range {
    u16 low_00;
    u16 high_02;
    u16 table_04;
    u16 base_06;
} Fn801E26E0Range;

typedef struct Fn801E26E0Special {
    u16 code_00;
    u16 index_02;
} Fn801E26E0Special;

typedef struct Fn801E26E0Table {
    Fn801E26E0Glyph *glyphs_00;
    u32 field_04;
} Fn801E26E0Table;

typedef struct Fn801E26E0Font {
    char pad_00[0x08];
    Fn801E26E0Table *tables_08;
} Fn801E26E0Font;

extern Fn801E26E0Font *font_file;
extern Fn801E26E0Range font_glyph_ranges[4];
extern Fn801E26E0Special font_special_glyphs[15];

void *text_find_glyph(u16 code, s32 *packed)
{
    Fn801E26E0Table *tables;
    Fn801E26E0Glyph *glyph;
    u32 i;
    Fn801E26E0Range *range;
    s32 found;
    Fn801E26E0Special *special;

    tables = font_file->tables_08;

    if (code >= 0x20 && code < 0x80) {
        glyph = tables[0].glyphs_00;
        glyph += (s32)(code - 0x20) / 2;
    } else {
        i = 0;
        range = font_glyph_ranges;
        found = 0;
        do {
            if (range->low_00 <= code && code <= range->high_02) {
                glyph = tables[range->table_04].glyphs_00;
                glyph += range->base_06 + (code - range->low_00);
                found = 1;
            } else {
                i++;
                range++;
            }
        } while (i < 4 && found == 0);
        if (found == 0) {
            i = 0;
            special = font_special_glyphs;
            do {
                if (code == special->code_00) {
                    glyph = tables[1].glyphs_00;
                    glyph += special->index_02;
                    found = 1;
                } else {
                    i++;
                    special++;
                }
            } while (i < 15 && found == 0);
        }
    }
    *packed = glyph->packed_00 != 0;
    return glyph->bitmap_04;
}
