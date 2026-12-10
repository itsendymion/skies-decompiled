typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Record {
    u8 pad_00[0x0F];
    s8 value_0F;
    short selector_10;
    u8 pad_12[0x4A];
} Record;

extern u8 menu_screen_table[];
extern u8 game_progress[];

int weapon_wielder_element_colour(int selector, u32 *out)
{
    s8 count;
    int i;

    *out = 0;
    count = *(s8 *)(menu_screen_table + 0x0C);
    for (i = 0; i < count; i++) {
        s8 index = *(s8 *)(game_progress + 0x328 + i);
        Record *record = (Record *)(game_progress + index * 0x5C);

        if (selector == record->selector_10) {
            switch (record->value_0F) {
            case 0:
                *out = 0xFF20FF0A;
                break;
            case 1:
                *out = 0xFFFF4020;
                break;
            case 2:
                *out = 0xFFC800FF;
                break;
            case 3:
                *out = 0xFF0096FF;
                break;
            case 4:
                *out = 0xFFFFC800;
                break;
            case 5:
                *out = 0xFFDCDCDC;
                break;
            default:
                *out = 0xFFFFFFFF;
                break;
            }
            return 1;
        }
    }
    return 0;
}
