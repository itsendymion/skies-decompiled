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
/* The amount fields occupy 0x90-byte records in two groups. */
typedef struct ResourceAmountEntry
{
    int amount;
    u8 rest[0x8c];
} ResourceAmountEntry;
typedef struct ResourceAmounts
{
    u8 header[0x12c];
    ResourceAmountEntry first[8], second[8];
} ResourceAmounts;
extern ResourceAmounts *ship_battle_table;
extern int ship_route_entry_index, party_ship_id, enemy_ship_id, ship_command_pool_head[];
extern u8 event_flag_bits[];
extern ResourceRecord *ship_crew_entry_find(int);
extern void *ship_party_record(void), *ship_side_records(void);
extern int ship_status_counter_positive(int, int, int);
extern void ship_display_slot_add_status(s16, u16), ship_display_slot_flash_or_remove_bits(s16, u16, int);
extern void ship_display_slot_set_mode(s16, s16), ship_display_slot_set_target(s16, int), ship_display_slot_show(s16),
    ship_display_slot_start_fade(s16, int, int, int);
void ship_side_apply_amount_and_status(int mode)
{
    int amount, result;
    int slot, effect;
    ResourceRecord *record;
    u16 set, keep, clear;
    /* Initialize all status masks together before querying either mode. */
    set = keep = clear = 0;
    if (mode == 0)
    {
        amount = ship_battle_table->first[ship_route_entry_index].amount;
        record = ship_crew_entry_find(party_ship_id);
        ship_party_record();
        result = ship_status_counter_positive(0, 0, 2);
        if (result != 0)
            set |= 0x400;
        if (result == 0)
            clear |= 0x400;
        result = ship_status_counter_positive(0, 0, 3);
        if (result != 0)
            set |= 0x200;
        if (result == 0)
            clear |= 0x200;
        result = ship_status_counter_positive(0, 0, 8);
        if (result != 0)
            keep |= 0x80;
        if (result == 0)
            clear |= 0x80;
        result = ship_status_counter_positive(0, 0, 12);
        if (result != 0)
            keep |= 0x20;
        if (result == 0)
            clear |= 0x20;
        slot = 0;
    }
    else
    {
        amount = ship_battle_table->second[ship_route_entry_index].amount;
        record = ship_crew_entry_find(enemy_ship_id);
        ship_side_records();
        result = ship_status_counter_positive(1, ship_command_pool_head[record->index], 2);
        if (result != 0)
            set |= 0x400;
        if (result == 0)
            clear |= 0x400;
        result = ship_status_counter_positive(1, ship_command_pool_head[record->index], 3);
        if (result != 0)
            set |= 0x200;
        if (result == 0)
            clear |= 0x200;
        result = ship_status_counter_positive(1, ship_command_pool_head[record->index], 8);
        if (result != 0)
            keep |= 0x80;
        if (result == 0)
            clear |= 0x80;
        result = ship_status_counter_positive(1, ship_command_pool_head[record->index], 12);
        if (result != 0)
            keep |= 0x20;
        if (result == 0)
            clear |= 0x20;
        slot = 1;
    }
    if ((record->value += amount) > record->maximum)
        record->value = record->maximum;
    if (amount > 0 || set != (record->flags & 0x600))
    {
        if (amount > 0 && set != (record->flags & 0x600))
            effect = 4;
        else if (amount > 0 && set == (record->flags & 0x600))
            effect = 3;
        else if (amount <= 0 && set != (record->flags & 0x600))
            effect = 5;
        else
            effect = 1;
        if ((set & 0x400) != 0 && (set & 0x400) != (record->flags & 0x400))
        {
            ship_display_slot_add_status((s16)slot, 0x400);
            ship_display_slot_flash_or_remove_bits((s16)slot, clear, 0);
            record->flags &= keep;
            record->flags |= set;
        }
        else if ((set & 0x200) != 0 && (set & 0x200) != (record->flags & 0x200))
        {
            ship_display_slot_add_status((s16)slot, 0x200);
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
