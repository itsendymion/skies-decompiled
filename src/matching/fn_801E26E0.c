typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextFindGlyphGlyph {
    u16 packed_00;
    u16 pad_02;
    void *bitmap_04;
} TextFindGlyphGlyph;

typedef struct TextFindGlyphRange {
    u16 low_00;
    u16 high_02;
    u16 table_04;
    u16 base_06;
} TextFindGlyphRange;

typedef struct TextFindGlyphSpecial {
    u16 code_00;
    u16 index_02;
} TextFindGlyphSpecial;

typedef struct TextFindGlyphTable {
    TextFindGlyphGlyph *glyphs_00;
    u32 field_04;
} TextFindGlyphTable;

typedef struct TextFindGlyphFont {
    char pad_00[0x08];
    TextFindGlyphTable *tables_08;
} TextFindGlyphFont;

extern TextFindGlyphFont *font_file;
extern TextFindGlyphRange font_glyph_ranges[4];
extern TextFindGlyphSpecial font_special_glyphs[15];

void *text_find_glyph(u16 code, s32 *packed)
{
    TextFindGlyphTable *tables;
    TextFindGlyphGlyph *glyph;
    u32 i;
    TextFindGlyphRange *range;
    s32 found;
    TextFindGlyphSpecial *special;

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
