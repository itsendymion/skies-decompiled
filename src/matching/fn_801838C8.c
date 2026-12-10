extern unsigned char game_progress[];
extern unsigned char party_derived_stats[];

int item_use_stat_value(int selector, int index) {
    int result = 0;
    unsigned char* compact = game_progress + index * 0x5C;
    unsigned char* extended = party_derived_stats + index * 0x78;

    switch (selector) {
    case 54:
        result = *(short*)(extended + 0x48);
        break;
    case 55:
        result = *(short*)(extended + 0x4A);
        break;
    case 56:
        result = *(short*)(extended + 0x4C);
        break;
    case 57:
        result = *(short*)(extended + 0x4E);
        break;
    case 58:
        result = *(short*)(extended + 0x50);
        break;
    case 59:
        result = *(short*)(compact + 0x1A);
        break;
    case 60:
        result = *(signed char*)(compact + 0xE);
        break;
    }

    return result;
}
