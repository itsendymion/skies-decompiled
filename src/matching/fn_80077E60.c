typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn80077E60Item {
    u8 pad_00[0x11];
    s8 level_11;
    u8 pad_12[0x0E];
} Fn80077E60Item;

typedef struct Fn80077E60Gear {
    u8 pad_00[0x11];
    s8 mask_11;
    u8 pad_12[0x16];
} Fn80077E60Gear;

typedef struct Fn80077E60Member {
    u8 pad_000[0x102];
    s16 weapon_102;
    s16 armor_104;
} Fn80077E60Member;

typedef struct Fn80077E60Party {
    u8 pad_000[0x328];
    s8 class_328[4];
} Fn80077E60Party;

extern Fn80077E60Item weapon_records[];
extern Fn80077E60Gear armor_records[];
extern Fn80077E60Gear accessory_records[];
extern Fn80077E60Member *battle_members[4];
extern Fn80077E60Party game_progress;

extern s32 item_category(s16 item);
extern s8 inventory_owned_count(s16 item);

s32 battle_member_can_equip(s32 member, s16 item) {
    s32 shift;
    s32 class;
    s32 category;
    s8 count;
    s32 i;

    class = game_progress.class_328[member];
    shift = 5 - class;
    category = item_category(item);
    count = inventory_owned_count(item);

    switch (category) {
    case 0:
        if (class == weapon_records[item].level_11) {
            return 1;
        }
        break;
    case 1:
        if (((1 << shift) & armor_records[(s16)(item - 0x50)].mask_11) != 0) {
            for (i = 0; i < 4; i++) {
                if (battle_members[i] != 0 && item == battle_members[i]->weapon_102 && member != i) {
                    count--;
                    if (count <= 0) {
                        return 0;
                    }
                }
            }
            return 1;
        }
        break;
    case 2:
        if (((1 << shift) & accessory_records[(s16)(item - 0xA0)].mask_11) != 0) {
            for (i = 0; i < 4; i++) {
                if (battle_members[i] != 0 && item == battle_members[i]->armor_104 && member != i) {
                    count--;
                    if (count <= 0) {
                        return 0;
                    }
                }
            }
            return 1;
        }
        break;
    }
    return 0;
}
