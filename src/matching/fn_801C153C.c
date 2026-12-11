typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct ShipSlotPartStatusGear {
    u8 pad_00[0x11];
    s8 mask_11;
    u8 pad_12[0x16];
} ShipSlotPartStatusGear;

typedef struct ShipSlotPartStatusShipPart {
    u8 pad_00[0x11];
    s8 mask_11;
    u8 slot_12;
    u8 pad_13[0x11];
} ShipSlotPartStatusShipPart;

typedef struct ShipSlotPartStatusState {
    u8 pad_000[0x1568];
    s8 ship_1568;
    u8 pad_1569[0x17];
    s16 ship_parts_1580[5];
    s16 ship_items_158A[3];
} ShipSlotPartStatusState;

extern ShipSlotPartStatusState game_progress;
extern ShipSlotPartStatusShipPart ship_cannon_records[];
extern ShipSlotPartStatusGear ship_accessory_records[];
#define CLASS_ALLOWED(mask, shift) ((((1 << (shift)) & (mask)) != 0 ? 1 : 0) != 0)

extern s32 item_category(s32 id);
extern s32 inventory_owned_count(s32 id);

s32 ship_slot_part_status(s32 member, s32 id)
{
    s32 category = item_category(id);
    s32 ship;

    inventory_owned_count(id);
    ship = game_progress.ship_1568;

    switch (category) {
    case 5:
        if (ship == -1) {
            return 2;
        }
        if (CLASS_ALLOWED(ship_cannon_records[(s16)(id - 0x190)].mask_11, 5 - ship)) {
            if ((s16)member == 4) {
                if ((s32)ship_cannon_records[(s16)(id - 0x190)].slot_12 == 3) {
                    return 1;
                }
            } else if ((s32)ship_cannon_records[(s16)(id - 0x190)].slot_12 != 3) {
                return (s16)(game_progress.ship_parts_1580[(s16)member] == (s16)id);
            }
        }
        break;
    case 6:
        if (ship == -1) {
            return 2;
        }
        ship = 5 - ship;
        if ((1 << ship) & ship_accessory_records[(s16)(id - 0x1B8)].mask_11) {
            return (s16)(game_progress.ship_items_158A[(s16)member] == (s16)id);
        }
        break;
    case 1:
    case 2:
        break;
    }
    return 2;
}
