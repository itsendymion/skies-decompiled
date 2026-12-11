typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct EquipmentCheckUsableWeapon {
    u8 pad_00[0x11];
    s8 member_11;
    u8 pad_12[0x0E];
} EquipmentCheckUsableWeapon;

typedef struct EquipmentCheckUsableGear {
    u8 pad_00[0x11];
    s8 mask_11;
    u8 pad_12[0x16];
} EquipmentCheckUsableGear;

typedef struct EquipmentCheckUsableShipPart {
    u8 pad_00[0x11];
    s8 mask_11;
    u8 slot_12;
    u8 pad_13[0x11];
} EquipmentCheckUsableShipPart;

typedef struct EquipmentCheckUsableMember {
    u8 pad_00[0x12];
    s16 armor_12;
    s16 accessory_14;
    u8 pad_16[0x46];
} EquipmentCheckUsableMember;

typedef struct EquipmentCheckUsableState {
    EquipmentCheckUsableMember members_000[8];
    u8 pad_2E0[0x48];
    s8 party_328[4];
    u8 pad_32C[0x123C];
    s8 ship_1568;
    u8 pad_1569[0x17];
    s16 ship_parts_1580[5];
    s16 ship_items_158A[3];
} EquipmentCheckUsableState;

extern EquipmentCheckUsableState game_progress;
extern EquipmentCheckUsableWeapon weapon_records[];   /* weapons (category 0) */
extern EquipmentCheckUsableGear armor_records[];     /* armor (category 1, ids 0x50..) */
extern EquipmentCheckUsableGear accessory_records[];     /* accessories (category 2, ids 0xA0..) */
extern EquipmentCheckUsableShipPart ship_cannon_records[];
extern EquipmentCheckUsableGear ship_accessory_records[];
/* Retail tests the ship-part class bit as a 0/1 value (cntlzw/srwi truth value). */
#define CLASS_ALLOWED(mask, shift) ((((1 << (shift)) & (mask)) != 0 ? 1 : 0) != 0)

extern s32 item_category(s32 id);
extern s32 inventory_owned_count(s32 id);

s32 equipment_check_usable(s32 member, s32 id)
{
    s32 shift = 5 - member;
    s32 category = item_category(id);
    s32 count = inventory_owned_count(id);
    s32 ship = game_progress.ship_1568;
    s32 i;

    switch (category) {
    case 0:
        if (weapon_records[(s16)id].member_11 == member) {
            return 2;
        }
        break;
    case 1:
        if ((1 << shift) & armor_records[(s16)(id - 0x50)].mask_11) {
            for (i = 0; i < 4; i++) {
                s32 other = game_progress.party_328[i];

                if ((s16)id == game_progress.members_000[other].armor_12 && member != other) {
                    if ((s8)--count <= 0) {
                        return 1;
                    }
                }
            }
            return 2;
        }
        break;
    case 2:
        if ((1 << shift) & accessory_records[(s16)(id - 0xA0)].mask_11) {
            for (i = 0; i < 4; i++) {
                s32 other = game_progress.party_328[i];

                if ((s16)id == game_progress.members_000[other].accessory_14 && member != other) {
                    if ((s8)--count <= 0) {
                        return 1;
                    }
                }
            }
            return 2;
        }
        break;
    case 5:
        if (ship == -1) {
            return 0;
        }
        if (CLASS_ALLOWED(ship_cannon_records[(s16)(id - 0x190)].mask_11, 5 - ship)) {
            if (member == 4) {
                if ((s32)ship_cannon_records[(s16)(id - 0x190)].slot_12 == 3) {
                    return 1;
                }
            } else if ((s32)ship_cannon_records[(s16)(id - 0x190)].slot_12 != 3) {
                for (i = 0; i < 5; i++) {
                    if (game_progress.ship_parts_1580[i] == (s16)id && member != i) {
                        if ((s8)--count <= 0) {
                            return 1;
                        }
                    }
                }
                return 2;
            }
        }
        break;
    case 6:
        if (ship == -1) {
            return 0;
        }
        ship = 5 - ship;
        if ((1 << ship) & ship_accessory_records[(s16)(id - 0x1B8)].mask_11) {
            for (i = 0; i < 3; i++) {
                if (game_progress.ship_items_158A[i] == (s16)id && member != i) {
                    if ((s8)--count <= 0) {
                        return 1;
                    }
                }
            }
            return 2;
        }
        break;
    }
    return 0;
}
