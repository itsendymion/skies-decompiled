typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct {
    s8 key;
    char pad;
    s16 value;
} KeyValueEntry;

typedef struct {
    char pad_00[0x18];
    s16 value_18;
    s16 value_1A;
    KeyValueEntry entries[1];
} Family0Entry;

typedef struct {
    char pad_00[0x18];
    KeyValueEntry entries[4];
} Family40Entry;

typedef struct {
    char pad_00[0x12];
    KeyValueEntry entries[4];
    char pad_22[6];
} Family6Entry;

typedef struct {
    char pad_00[0x14];
    s16 value_14;
    s16 value_16;
    char pad_18[2];
    KeyValueEntry entries[1];
    char pad_1E[6];
} Family5Entry;

extern Family0Entry weapon_records[];
extern Family40Entry armor_records[];
extern Family40Entry accessory_records[];
extern Family5Entry ship_cannon_records[];
extern Family6Entry ship_accessory_records[];

extern s32 item_category(s32 arg0);

s16 inventory_item_value_by_kind(s32 arg0, s32 arg1) {
    s16 result = 0;
    s32 i = 0;

    switch (item_category(arg0)) {
    case 0: {
        s16 id = arg0;
        KeyValueEntry *entry = weapon_records[id].entries;

        if (entry->key == arg1) {
            result = entry->value;
        }

        if (arg1 == 0x10) {
            result = (s16)(result + weapon_records[id].value_18);
        }

        if (arg1 == 0x13) {
            result += weapon_records[id].value_1A;
        }
        break;
    }
    case 1: {
        s16 id = arg0;
        KeyValueEntry *entry = armor_records[id - 0x50].entries;

        do {
            if (entry->key == arg1) {
                result = (s16)(result + entry->value);
            }
            i++;
            entry++;
        } while (i < 4);
        break;
    }
    case 2: {
        s16 id = arg0;
        KeyValueEntry *entry = accessory_records[id - 0xA0].entries;

        do {
            if (entry->key == arg1) {
                result = (s16)(result + entry->value);
            }
            i++;
            entry++;
        } while (i < 4);
        break;
    }
    case 5: {
        s16 id = arg0;
        KeyValueEntry *keyValue = ship_cannon_records[id - 0x190].entries;

        do {
            if (keyValue->key == arg1) {
                result = (s16)(result + keyValue->value);
            }
            i++;
            keyValue++;
        } while (i < 1);

        if (arg1 == 0x10) {
            result = (s16)(result + ship_cannon_records[id - 0x190].value_14);
        }

        if (arg1 == 0x13) {
            result += ship_cannon_records[id - 0x190].value_16;
        }
        break;
    }
    case 6: {
        s16 id = arg0;
        KeyValueEntry *entry = ship_accessory_records[id - 0x1B8].entries;

        do {
            if (entry->key == arg1) {
                result = (s16)(result + entry->value);
            }
            i++;
            entry++;
        } while (i < 4);
        break;
    }
    }

    return result;
}
