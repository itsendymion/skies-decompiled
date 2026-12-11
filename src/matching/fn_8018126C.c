typedef signed char s8;
typedef unsigned char u8;

typedef struct MoonberryScreenNextSpecialArtEntry {
    int field00;
    int field04;
    u8 field08;
    unsigned char pad09[3];
    void *field0C;
    unsigned char pad10[0x70];
} MoonberryScreenNextSpecialArtEntry;

typedef struct MoonberryScreenNextSpecialArtIndexState {
    unsigned char pad000[0x7C];
    int offset07C;
} MoonberryScreenNextSpecialArtIndexState;

extern MoonberryScreenNextSpecialArtIndexState menu_page_records;
extern unsigned char game_progress[];
extern void inventory_query_run(MoonberryScreenNextSpecialArtEntry *entry, s8 value,
                        int arg2, int arg3, int mode);

void *moonberry_screen_next_special_art(void) {
    MoonberryScreenNextSpecialArtEntry entry;
    s8 value = (s8)game_progress[menu_page_records.offset07C + 0x328];

    inventory_query_run(&entry, value, 0, 0, 2);
    return entry.field0C;
}
