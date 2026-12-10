typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn8007B328Slot {
    s32 kind_00;
    u8 pad_04[2];
    s16 resource_06;
    u8 pad_08[5];
    s8 pending_0D;
    u8 pad_0E[0x12];
} Fn8007B328Slot;

typedef struct Fn8007B328Record {
    u8 pad_00[0xFE];
    u8 uses_FE;
} Fn8007B328Record;

typedef struct Fn8007B328Item {
    u8 pad_00[0x14];
    s8 consumable_14;
    u8 pad_15[0xF];
} Fn8007B328Item;

typedef struct Fn8007B328Entry {
    u8 pad_00[3];
    s8 cursor_03;
    u8 pad_04[8];
    s16 item_0C;
    u8 pad_0E[2];
} Fn8007B328Entry;

typedef struct Fn8007B328Owner {
    u8 pad_00[0x24];
    Fn8007B328Entry *menu_24;
} Fn8007B328Owner;

typedef struct Fn8007B328Global {
    u8 pad_00[0xA];
    s16 budget_0A;
} Fn8007B328Global;

extern Fn8007B328Slot battle_command_records[];
extern Fn8007B328Record *battle_members[];
extern const Fn8007B328Item item_records[];
extern s32 battle_turn_slot;
extern Fn8007B328Owner *battle_category_menu;
extern Fn8007B328Global *party_spirit;

extern void battle_id_table_add(s16 id);
extern void battle_id_table_release(s16 id);

/* Returns a pending item reservation of the acting slot. */
static inline void release_pending(s32 index)
{
    s8 pending;
    s16 resource;
    const Fn8007B328Item *entry;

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
    Fn8007B328Entry *menu;
    s16 item;
    const Fn8007B328Item *entry;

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
