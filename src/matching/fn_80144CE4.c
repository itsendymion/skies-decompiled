typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipResolveSlotAfterPlayCard {
    s16 result_00;
    u8 pad_02[0x0C];
    s8 kind_0E;
    u8 pad_0F[0x0D];
    s16 flags_1C;
    u8 pad_1E[6];
    u8 first_24;
    u8 first_25;
    s8 kind_26;
    u8 pad_27[0x0D];
    s16 flags_34;
    u8 pad_36[6];
    u8 second_3C;
    u8 second_3D;
} ShipResolveSlotAfterPlayCard;

typedef struct ShipResolveSlotAfterPlayTable {
    s16 first_00;
    s16 second_02;
    s16 busy_04;
    u8 pad_06[0x26];
    ShipResolveSlotAfterPlayCard cards_2C[1];
} ShipResolveSlotAfterPlayTable;

typedef struct ShipResolveSlotAfterPlayEntry {
    u8 pad_00[0x2C];
    s16 result_2C;
    u8 pad_2E[0x22];
    u8 first_50;
    u8 first_51;
    u8 pad_52[0x16];
    u8 second_68;
    u8 second_69;
} ShipResolveSlotAfterPlayEntry;

extern ShipResolveSlotAfterPlayTable *ship_battle_table;

extern s16 ship_card_score_clash(ShipResolveSlotAfterPlayCard *card);
extern void ship_party_play_card(s32 slot);
extern void ship_apply_played_card(s32 slot);
extern void ship_record_select_binary_mode(s32 slot, s32 side);
extern void ship_apply_slot_score(s32 slot, s32 result);

void ship_resolve_slot_after_play(s32 slot, s32 side)
{
    ShipResolveSlotAfterPlayCard *card;
    ShipResolveSlotAfterPlayEntry *entry;
    s32 result;

    if (ship_battle_table->busy_04 != 0) {
        return;
    }
    if (side == 0) {
        card = &ship_battle_table->cards_2C[slot];
        ship_battle_table->cards_2C[slot].result_00 = ship_card_score_clash(card);
        if (card->kind_26 == 3) {
            card->flags_34 |= 2;
        }
        if (card->kind_0E == 3) {
            card->flags_1C |= 2;
        }
        entry = (ShipResolveSlotAfterPlayEntry *)((u8 *)ship_battle_table + slot * 0x3E);
        if (entry->result_2C == 1) {
            entry->first_50 = ship_battle_table->first_00;
            entry->second_68 = ship_battle_table->second_02;
            ship_party_play_card(slot);
            result = 0;
        } else {
            entry->second_68 = ship_battle_table->second_02;
            entry->first_50 = ship_battle_table->first_00;
            ship_apply_played_card(slot);
            result = 1;
        }
        ship_record_select_binary_mode(slot, 0);
    } else {
        entry = (ShipResolveSlotAfterPlayEntry *)((u8 *)ship_battle_table + slot * 0x3E);
        if (entry->result_2C == 1) {
            ship_apply_played_card(slot);
            result = 1;
            entry->second_69 = ship_battle_table->second_02;
            entry->first_51 = ship_battle_table->first_00;
        } else {
            ship_party_play_card(slot);
            result = 0;
            entry->first_51 = ship_battle_table->first_00;
            entry->second_69 = ship_battle_table->second_02;
        }
        ship_record_select_binary_mode(slot, 1);
    }
    ship_apply_slot_score(slot, result);
}
