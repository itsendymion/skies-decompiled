typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleSlotPendingItemReservationSlot {
    s32 kind_00;
    u8 pad_04[2];
    s16 resource_06;
    u8 pad_08[5];
    s8 pending_0D;
    u8 pad_0E[0x12];
} BattleSlotPendingItemReservationSlot;

typedef struct BattleSlotPendingItemReservationRecord {
    u8 pad_00[0xFE];
    u8 uses_FE;
} BattleSlotPendingItemReservationRecord;

typedef struct BattleSlotPendingItemReservationItem {
    u8 pad_00[0x14];
    s8 consumable_14;
    u8 pad_15[0xF];
} BattleSlotPendingItemReservationItem;

typedef struct BattleSlotPendingItemReservationEntry {
    u8 pad_00[3];
    s8 cursor_03;
    u8 pad_04[8];
    s16 item_0C;
    u8 pad_0E[2];
} BattleSlotPendingItemReservationEntry;

typedef struct BattleSlotPendingItemReservationOwner {
    u8 pad_00[0x24];
    BattleSlotPendingItemReservationEntry *menu_24;
} BattleSlotPendingItemReservationOwner;

typedef struct BattleSlotPendingItemReservationGlobal {
    u8 pad_00[0xA];
    s16 budget_0A;
} BattleSlotPendingItemReservationGlobal;

extern BattleSlotPendingItemReservationSlot battle_command_records[];
extern BattleSlotPendingItemReservationRecord *battle_members[];
extern const BattleSlotPendingItemReservationItem item_records[];
extern s32 battle_turn_slot;
extern BattleSlotPendingItemReservationOwner *battle_category_menu;
extern BattleSlotPendingItemReservationGlobal *party_spirit;

extern void battle_id_table_add(s16 id);
extern void battle_id_table_release(s16 id);

/* Returns a pending item reservation of the acting slot. */
static inline void release_pending(s32 index)
{
    s8 pending;
    s16 resource;
    const BattleSlotPendingItemReservationItem *entry;

    pending = battle_command_records[index].pending_0D;
    if (pending <= 0) {
        return;
    }
    switch (battle_command_records[battle_turn_slot].kind_00) {
    case 5:
        resource = battle_command_records[battle_turn_slot].resource_06;
        if (resource != -1) {
            entry = &item_records[resource - 0xF0];
            if (entry->consumable_14 != 0) {
                battle_id_table_add(resource);
            }
        }
        break;
    case 1:
        battle_members[index]->uses_FE++;
    case 2:
    case 8:
        party_spirit->budget_0A += pending;
        break;
    }
    battle_command_records[index].pending_0D = 0;
}

void battle_slot_pending_item_reservation(s32 index, s8 value, s32 type)
{
    BattleSlotPendingItemReservationEntry *menu;
    s16 item;
    const BattleSlotPendingItemReservationItem *entry;

    switch (type) {
    case 5:
        release_pending(index);
        menu = battle_category_menu->menu_24;
        item = menu[menu->cursor_03].item_0C;
        battle_command_records[battle_turn_slot].resource_06 = item;
        entry = &item_records[item - 0xF0];
        if (entry->consumable_14 != 0) {
            battle_id_table_release(item);
        }
        battle_command_records[index].pending_0D = 1;
        break;
    case 1:
        battle_members[index]->uses_FE--;
    case 2:
    case 8:
        release_pending(index);
        party_spirit->budget_0A -= value;
        battle_command_records[index].pending_0D = value;
        break;
    }
}
