typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef struct Item {
    s16 id;
    s8 count;
    u8 other;
} Item;
typedef struct Descriptor {
    u8 unknown[0x11];
    u8 flags;
    u8 tail[0x12];
} Descriptor;
extern s8 *ship_party_record(void);
extern s8 ship_command_window[];
extern Descriptor ship_item_records[], item_records[];
static inline s32 capacity(s32 mode) {
    s32 count = 0;
    switch (mode) {
    case 0:
        count = 30;
        break;
    case 1:
        count = 80;
        break;
    }
    return count;
}
static inline s32 party_count(void) {
    s32 count = 0;
    s8 *party = ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++)
            if (party[count] < 0)
                break;
    }
    return count;
}
static inline s32 available(s32 mode, Item *items, s32 index) {
    s32 count = 0;
    if (items != 0) {
        s32 party = party_count();
        s32 category = -1;
        s32 i;
        switch (mode) {
        case 0:
            category = 1;
            break;
        case 1:
            category = 2;
            break;
        }
        if (party > 0 && party <= 4 && category != -1) {
            for (i = 0; i < party; i++) {
                if (ship_command_window[0x14 + i * 5] == category &&
                    ship_command_window[0x16 + i * 5] == index)
                    count++;
            }
        }
        count = items[index].count - count;
    }
    return count;
}
static inline s32 allowed_first(s32 id) {
    s32 enabled = 0;
    if (id >= 0x1E0 && id <= 0x1FD) {
        if (ship_item_records[(u32)(id - 0x1E0)].flags & 1)
            enabled = 1;
    }
    return enabled;
}
static inline s32 allowed_second(s32 id) {
    s32 enabled = 0;
    if (id >= 0xF0 && id <= 0x13F) {
        if (item_records[(u32)(id - 0xF0)].flags & 1)
            enabled = 1;
    }
    return enabled;
}
/* Counts the usable entries of a 30-slot (mode 0) or 80-slot (mode 1) list. */
static inline s32 count_first(void) {
    Item *items;
    s32 total;
    s32 index;
    s8 *base;
    s16 *ids;

    total = 0;
    items = 0;
    base = ship_party_record();
    if (base != 0)
        items = (Item *)(base + 0x14E);
    if (items != 0) {
        ids = (s16 *)items;
        for (index = 0; index < 30; index++) {
            if (available(0, items, index) > 0 && allowed_first(ids[index * 2]))
                total++;
        }
    }
    return total;
}
static inline s32 count_second(void) {
    s32 total;
    s32 index;
    Item *items;
    s8 *base;
    s16 *ids;

    total = 0;
    items = 0;
    base = ship_party_record();
    if (base != 0)
        items = (Item *)(base + 0xE);
    if (items != 0) {
        ids = (s16 *)items;
        for (index = 0; index < 80; index++) {
            if (available(1, items, index) > 0 && allowed_second(ids[index * 2]))
                total++;
        }
    }
    return total;
}
s32 ship_item_page_count(s32 mode) {
    s32 pages = 1;
    s32 total = 0;
    switch (mode) {
    case 0:
        total = count_first();
        break;
    case 1:
        total = count_second();
        break;
    }
    if (total != 0)
        pages = (total + 5) / 6;
    return pages;
}
