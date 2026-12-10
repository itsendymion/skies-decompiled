typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct InventorySlot {
    s16 id;
    s8 count;
    u8 pad_03;
} InventorySlot;

typedef struct PartyInventory {
    u8 pad_000[0x354];
    InventorySlot items[80];
    InventorySlot weapons[80];
    InventorySlot armor[80];
} PartyInventory;

typedef struct ShipState {
    u8 pad_00[0x38];
    InventorySlot parts[80];
} ShipState;

typedef struct ItemDef {
    u8 pad_00[0x20];
} ItemDef;

typedef struct GearDef {
    u8 pad_00[0x28];
} GearDef;

typedef struct PartDef {
    u8 pad_00[0x11];
    u8 flags_11;
    u8 pad_12[0x12];
} PartDef;

typedef struct PlayerObject {
    u8 pad_000[0xB6];
    s16 item_B6;
    u8 pad_0B8[0x4A];
    s16 weapon_102;
    s16 armor_104;
} PlayerObject;

typedef struct MenuEntry {
    s8 active;
    s8 marker;
    u8 pad_02[2];
    s16 id;
    u8 pad_06[2];
    void *data;
    void *text;
} MenuEntry;

typedef struct MenuData {
    s8 count;
    s8 category;
    s8 available;
    s8 selected;
    s8 page;
    s8 page_count;
    s8 transition;
    u8 flags;
    MenuEntry entries[8];
} MenuData;

extern PartyInventory game_progress;
extern ShipState *party_spirit;
extern s32 battle_turn_slot;
extern PlayerObject *battle_members[4];
extern ItemDef weapon_records[];
extern GearDef armor_records[];
extern GearDef accessory_records[];
extern PartDef item_records[];
extern void *weapon_descriptions[];
extern void *armor_descriptions[];
extern void *accessory_descriptions[];
extern void *item_descriptions[];

extern s32 battle_member_can_equip(s32 member, s16 item);
extern s32 battle_slot_is_able(s8 member);

void battle_item_menu_fill_page(MenuData *data) {
    s32 shown;
    s32 member;
    s16 id;
    s32 index;
    s32 count;
    s32 scan;
    InventorySlot *slot;
    s32 category;
    s32 i;
    InventorySlot *gear;

    member = battle_turn_slot;
    data->available = 2;

    for (scan = 0, slot = game_progress.weapons; scan < 80; scan++, slot++) {
        if (slot->id != -1 && battle_member_can_equip(member, slot->id) != 0) {
            data->available |= 4;
            break;
        }
    }

    for (i = 0, gear = game_progress.armor; i < 80; i++, gear++) {
        if (gear->id != -1 && battle_member_can_equip(member, gear->id) != 0) {
            data->available |= 8;
            break;
        }
    }

    slot = party_spirit->parts;
    scan = 0;
    do {
        id = slot->id;
        if (id != -1) {
            index = id - 0xF0;
            if ((item_records[index].flags_11 & 2) != 0) {
                data->available |= 1;
                break;
            }
        }
        scan++;
        slot++;
    } while (scan < 80);

    category = data->category;
    for (;;) {
        if ((data->available & (1 << (category - 9))) != 0) {
            data->category = category;
            break;
        }
        category++;
        if (category > 14) {
            category = 9;
        }
    }

    switch (data->category) {
    case 10:
        slot = game_progress.items;
        for (i = count = 0; i < 80; i++) {
            if (slot->id != -1 && battle_member_can_equip(member, slot->id) != 0) {
                count++;
            }
            slot++;
        }
        data->page_count = count / 6;
        if (count % 6 != 0) {
            data->page_count++;
        }

        slot = game_progress.items;
        for (i = count = shown = 0; i < 80; i++) {
            id = slot->id;
            if (id != -1 && battle_member_can_equip(member, id) != 0) {
                if (data->page * 6 <= count) {
                    data->entries[shown].id = id;
                    data->entries[shown].data = &weapon_records[id];
                    data->entries[shown].text = weapon_descriptions[id];
                    if (id == battle_members[battle_turn_slot]->item_B6) {
                        data->entries[shown].marker = -1;
                    } else {
                        data->entries[shown].marker = -2;
                    }
                    data->entries[shown].active = 1;
                    shown++;
                }
                count++;
            }
            slot++;
            if (shown >= 6) {
                break;
            }
        }
        break;

    case 11:
        slot = game_progress.weapons;
        for (i = count = 0; i < 80; i++) {
            id = slot->id;
            if (id != -1 && battle_member_can_equip(member, id) != 0) {
                s32 remaining;
                s32 j;

                remaining = slot->count;
                for (j = 0; j <= 3; j++) {
                    if (battle_slot_is_able(j) != 0 && battle_turn_slot != j &&
                        id == battle_members[j]->weapon_102) {
                        remaining--;
                    }
                }
                if (remaining > 0) {
                    count++;
                }
            }
            slot++;
        }
        data->page_count = count / 6;
        if (count % 6 != 0) {
            data->page_count++;
        }

        slot = game_progress.weapons;
        for (i = count = shown = 0; i < 80; i++) {
            id = slot->id;
            if (id != -1 && battle_member_can_equip(member, id) != 0) {
                s32 remaining;
                s32 j;

                remaining = slot->count;
                index = id - 0x50;
                for (j = 0; j <= 3; j++) {
                    if (battle_slot_is_able(j) != 0 && battle_turn_slot != j &&
                        id == battle_members[j]->weapon_102) {
                        remaining--;
                    }
                }
                if (remaining > 0 && data->page * 6 <= count) {
                    data->entries[shown].id = id;
                    data->entries[shown].data = &armor_records[index];
                    data->entries[shown].text = armor_descriptions[index];
                    if (id == battle_members[battle_turn_slot]->weapon_102) {
                        data->entries[shown].marker = -1;
                    } else {
                        data->entries[shown].marker = -2;
                    }
                    data->entries[shown].active = 1;
                    shown++;
                }
                count++;
            }
            slot++;
            if (shown >= 6) {
                break;
            }
        }
        break;

    case 12:
        slot = game_progress.armor;
        for (i = count = 0; i < 80; i++) {
            id = slot->id;
            if (id != -1 && battle_member_can_equip(member, id) != 0) {
                s32 remaining;
                s32 j;

                remaining = slot->count;
                for (j = 0; j <= 3; j++) {
                    if (battle_slot_is_able(j) != 0 && battle_turn_slot != j &&
                        id == battle_members[j]->armor_104) {
                        remaining--;
                    }
                }
                if (remaining > 0) {
                    count++;
                }
            }
            slot++;
        }
        data->page_count = count / 6;
        if (count % 6 != 0) {
            data->page_count++;
        }

        slot = game_progress.armor;
        for (i = count = shown = 0; i < 80; i++) {
            id = slot->id;
            if (id != -1 && battle_member_can_equip(member, id) != 0) {
                s32 remaining;
                s32 j;

                remaining = slot->count;
                index = id - 0xA0;
                for (j = 0; j <= 3; j++) {
                    if (battle_slot_is_able(j) != 0 && battle_turn_slot != j &&
                        id == battle_members[j]->armor_104) {
                        remaining--;
                    }
                }
                if (remaining > 0 && data->page * 6 <= count) {
                    data->entries[shown].id = id;
                    data->entries[shown].data = &accessory_records[index];
                    data->entries[shown].text = accessory_descriptions[index];
                    if (id == battle_members[battle_turn_slot]->armor_104) {
                        data->entries[shown].marker = -1;
                    } else {
                        data->entries[shown].marker = -2;
                    }
                    data->entries[shown].active = 1;
                    shown++;
                }
                count++;
            }
            slot++;
            if (shown >= 6) {
                break;
            }
        }
        break;

    case 9:
    case 13:
    case 14:
        slot = party_spirit->parts;
        for (i = count = 0; i < 80; i++, slot++) {
            id = slot->id;
            if (id != -1) {
                index = id - 0xF0;
                if ((item_records[index].flags_11 & 2) != 0) {
                    count++;
                }
            }
        }
        data->page_count = count / 6;
        if (count % 6 != 0) {
            data->page_count++;
        }

        slot = party_spirit->parts;
        count = 0;
        for (i = shown = 0; i < 80; i++) {
            id = slot->id;
            if (id != -1) {
                index = id - 0xF0;
                if (((item_records[index].flags_11 >> 1) & 1) != 0) {
                    if (data->page * 6 <= count) {
                        data->entries[shown].id = id;
                        data->entries[shown].data = &item_records[index];
                        data->entries[shown].text = item_descriptions[index];
                        data->entries[shown].marker = slot->count;
                        data->entries[shown].active = 1;
                        shown++;
                    }
                    count++;
                }
            }
            slot++;
            if (shown >= 6) {
                break;
            }
        }
        break;
    }

    data->count = shown;
    for (; shown < 6; shown++) {
        data->entries[shown].id = -1;
        data->entries[shown].data = 0;
        data->entries[shown].marker = -1;
        data->entries[shown].active = 0;
    }
    data->transition = 0;
    data->flags = 0;
}
