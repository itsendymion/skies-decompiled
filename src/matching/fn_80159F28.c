typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

typedef struct ResourceRecord
{
    void *object;
    u16 flags;
    u16 field6;
    int value, maximum, index;
} ResourceRecord;

typedef struct ResourceAmountEntry
{
    u8 rest[0x18];
    int pending;
} ResourceAmountEntry;

extern u8 ship_side_entries[];
extern int party_ship_id, enemy_ship_id, ship_command_pool_head[];
extern u8 event_flag_bits[];
extern ResourceRecord *ship_crew_entry_find(int);
extern u8 *ship_party_record(void), *ship_side_records(void);
extern int ship_status_counter_positive(int, int, int);
extern void ship_display_slot_add_status(s16, u16), ship_display_slot_flash_or_remove_bits(s16, u16, int);
extern void ship_display_slot_set_mode(s16, s16), ship_display_slot_set_target(s16, int), ship_display_slot_show(s16),
    ship_display_slot_start_fade(s16, int, int, int);

/*
 * Applies the side entry's damage (+0x0C) to a ship record, rebuilds its
 * status masks from counter kinds 2/3/8/12 and updates the ship's display slot.
 * Damage counterpart of ship_side_apply_amount_and_status.
 */
void ship_crew_subtract_hit(int mode)
{
    int amount, result;
    int slot, effect;
    ResourceRecord *record;
    ResourceAmountEntry *entry;
    u8 *base;
    u16 set, keep, clear;

    /* Side entry whose byte +0x11 equals mode, else entry 1 (0x90 bytes each). */
    base = ship_side_entries + 0x90;
    if ((signed char)ship_side_entries[0x11] == mode)
        base = ship_side_entries;
    set = keep = clear = 0;
    if (mode == 0)
    {
        amount = -*(int *)(base + 0xC);
        record = ship_crew_entry_find(enemy_ship_id);
        entry = (ResourceAmountEntry *)(ship_side_records() + record->index * 0x10C);
        result = ship_status_counter_positive(1, ship_command_pool_head[record->index], 2);
        if (result != 0)
            keep |= 0x400;
        if (result == 0)
            clear |= 0x400;
        result = ship_status_counter_positive(1, ship_command_pool_head[record->index], 3);
        if (result != 0)
            keep |= 0x200;
        if (result == 0)
            clear |= 0x200;
        result = ship_status_counter_positive(1, ship_command_pool_head[record->index], 8);
        if (result != 0)
            set |= 0x80;
        if (result == 0)
            clear |= 0x80;
        result = ship_status_counter_positive(1, ship_command_pool_head[record->index], 12);
        if (result != 0)
            set |= 0x20;
        if (result == 0)
            /* Retail quirk: clears 0x80, not 0x20 (mode 1 uses 0x20). */
            clear |= 0x80;
        slot = 1;
    }
    else
    {
        amount = -*(int *)(base + 0xC);
        record = ship_crew_entry_find(party_ship_id);
        entry = (ResourceAmountEntry *)(ship_party_record() + 0x238);
        result = ship_status_counter_positive(0, 0, 2);
        if (result != 0)
            keep |= 0x400;
        if (result == 0)
            clear |= 0x400;
        result = ship_status_counter_positive(0, 0, 3);
        if (result != 0)
            keep |= 0x200;
        if (result == 0)
            clear |= 0x200;
        result = ship_status_counter_positive(0, 0, 8);
        if (result != 0)
            set |= 0x80;
        if (result == 0)
            clear |= 0x80;
        result = ship_status_counter_positive(0, 0, 12);
        if (result != 0)
            set |= 0x20;
        if (result == 0)
            clear |= 0x20;
        slot = 0;
    }
    if ((record->value += amount) < 0)
        record->value = 0;
    if (record->value <= 0 || entry->pending <= 0)
        entry->pending = 0;
    if (amount < 0 || set != (record->flags & 0xA0))
    {
        /* Effect code: 4 damage + status change, 3 damage, 5 status change, 1 none. */
        if (amount < 0 && set != (record->flags & 0xA0))
            effect = 4;
        else if (amount < 0 && set == (record->flags & 0xA0))
            effect = 3;
        else if (amount >= 0 && set != (record->flags & 0xA0))
            effect = 5;
        else
            effect = 1;
        if ((set & 0x80) != 0 && (set & 0x80) != (record->flags & 0x80))
        {
            ship_display_slot_add_status((s16)slot, 0x80);
            ship_display_slot_flash_or_remove_bits((s16)slot, clear, 0);
            record->flags &= keep;
            record->flags |= set;
        }
        else if ((set & 0x20) != 0 && (set & 0x20) != (record->flags & 0x20))
        {
            ship_display_slot_add_status((s16)slot, 0x20);
            ship_display_slot_flash_or_remove_bits((s16)slot, clear, 0);
            record->flags &= keep;
            record->flags |= set;
        }
        else
        {
            ship_display_slot_flash_or_remove_bits((s16)slot, clear, 0);
            record->flags &= keep;
            record->flags |= set;
            ship_display_slot_add_status((s16)slot, record->flags);
        }
        if (!(*(u32 *)(event_flag_bits + 0x88) & 0x40000000))
        {
            ship_display_slot_set_mode((s16)slot, (s16)effect);
            ship_display_slot_set_target((s16)slot, amount);
            ship_display_slot_show((s16)slot);
            ship_display_slot_start_fade((s16)slot, 2, 10, 60);
        }
    }
}
