typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleMemberCanEquipItem {
    u8 pad_00[0x11];
    s8 level_11;
    u8 pad_12[0x0E];
} BattleMemberCanEquipItem;

typedef struct BattleMemberCanEquipGear {
    u8 pad_00[0x11];
    s8 mask_11;
    u8 pad_12[0x16];
} BattleMemberCanEquipGear;

typedef struct BattleMemberCanEquipMember {
    u8 pad_000[0x102];
    s16 weapon_102;
    s16 armor_104;
} BattleMemberCanEquipMember;

typedef struct BattleMemberCanEquipParty {
    u8 pad_000[0x328];
    s8 class_328[4];
} BattleMemberCanEquipParty;

extern BattleMemberCanEquipItem weapon_records[];
extern BattleMemberCanEquipGear armor_records[];
extern BattleMemberCanEquipGear accessory_records[];
extern BattleMemberCanEquipMember *battle_members[4];
extern BattleMemberCanEquipParty game_progress;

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
