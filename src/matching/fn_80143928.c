typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipPartyPlayCardCard {
    s8 kind_00;
    u8 byte_01;
    s8 slot_02;
    s8 byte_03;
    u8 pad_04;
    s8 type_05;
    s16 index_06;
    s8 last_08;
    u8 byte_09;
    u8 pad_0A[2];
    s16 value_0C;
    s16 flags_0E;
    s16 cost_10;
    s16 value_12;
    s16 value_14;
    u8 pad_16[0x3E - 0x16];
} ShipPartyPlayCardCard;

typedef struct ShipPartyPlayCardOutput {
    u8 byte_00;
    u8 byte_01;
    u8 byte_02;
    u8 byte_03;
    u8 byte_04;
    u8 byte_05;
    u8 byte_06;
    u8 state_07;
    s16 value_08;
    s16 value_0A;
    s32 value_0C;
} ShipPartyPlayCardOutput;

typedef struct ShipPartyPlayCardBlock {
    u8 pad_00[0x0C];
    s32 total_0C;
    ShipPartyPlayCardOutput outputs_10[8];
} ShipPartyPlayCardBlock;

typedef struct ShipPartyPlayCardEntry {
    u8 pad_000[0x126];
    s16 value_126;
} ShipPartyPlayCardEntry;

typedef struct ShipPartyPlayCardActor {
    u8 pad_00[6];
    s16 cost_06;
    u8 pad_08[0x88];
} ShipPartyPlayCardActor;

typedef struct ShipPartyPlayCardStatus {
    s16 state_00;
    u8 pad_02[6];
    s16 value_08;
    u8 pad_0A[0x3E - 0x0A];
} ShipPartyPlayCardStatus;

typedef struct ShipPartyPlayCardResult {
    u8 pad_00[7];
    s8 state_07;
} ShipPartyPlayCardResult;

typedef struct ShipPartyPlayCardTarget {
    u8 pad_00[0x5C];
    u32 flags_5C;
} ShipPartyPlayCardTarget;

typedef struct ShipPartyPlayCardTable {
    s16 flags_00;
    u8 pad_02[2];
    s16 busy_04;
    u8 pad_06[0x1A];
    ShipPartyPlayCardTarget *first_20;
    void *second_24;
    u8 pad_28;
    u8 flags_29;
    u8 flags_2A;
} ShipPartyPlayCardTable;

typedef struct ShipPartyPlayCardSource {
    u8 pad_00[0x34];
    f32 limit_34;
    f32 limit_38;
} ShipPartyPlayCardSource;

typedef struct ShipPartyPlayCardSlot {
    s16 id_00;
    s8 count_02;
    u8 pad_03;
} ShipPartyPlayCardSlot;

typedef struct ShipPartyPlayCardParty {
    u8 pad_000[6];
    s16 value_06;
    s16 value_08;
    u8 pad_00A[4];
    ShipPartyPlayCardSlot items_00E[0x50];
    ShipPartyPlayCardSlot spells_14E[0x1E];
    u8 pad_1C6[0x0E];
    struct {
        u8 count_00;
        u8 pad_01[0x1B];
    } uses_1D4[1];
} ShipPartyPlayCardParty;

typedef struct ShipPartyPlayCardWeapon {
    u8 pad_00[0x24];
    s8 flag_24;
    u8 pad_25;
    s16 kind_26;
    s8 cost_28;
    u8 pad_29[7];
} ShipPartyPlayCardWeapon;

typedef struct ShipPartyPlayCardItem {
    u8 pad_00[0x14];
    s8 chance_14;
    u8 pad_15[0x0F];
} ShipPartyPlayCardItem;

typedef struct ShipPartyPlayCardSpell {
    u8 pad_00[0x12];
    u8 kind_12;
    u8 pad_13;
    s8 chance_14;
    u8 pad_15[0x0F];
} ShipPartyPlayCardSpell;

typedef struct ShipPartyPlayCardSpecial {
    u8 pad_00[0x17];
    s8 cost_17;
    u8 pad_18[0x0C];
} ShipPartyPlayCardSpecial;

typedef struct ShipPartyPlayCardClass {
    u8 pad_00[6];
    s16 bonus_06;
    u8 pad_08[0x70];
} ShipPartyPlayCardClass;

extern u8 *ship_battle_table;
extern s32 ship_card_play_kind;
extern ShipPartyPlayCardSource *ship_route_entry;
extern ShipPartyPlayCardWeapon magic_records[];
extern ShipPartyPlayCardItem item_records[];
extern ShipPartyPlayCardSpell ship_item_records[];
extern ShipPartyPlayCardSpecial crew_records[];
extern ShipPartyPlayCardClass party_derived_stats[];

extern ShipPartyPlayCardParty *ship_party_record(void);
extern void ship_record_party_attack(ShipPartyPlayCardCard *card, s32 outer, s32 inner);
extern s32 ship_roll_run_away(void *result, void *first, void *second);
extern void ship_command_records_process_64_75(ShipPartyPlayCardOutput *output, s32 index);
extern s32 game_rand(void);

void ship_party_play_card(s32 slot)
{
    ShipPartyPlayCardParty *party;
    ShipPartyPlayCardCard *card;
    ShipPartyPlayCardBlock *block;
    s32 limit;
    s32 extra;
    s32 i;
    ShipPartyPlayCardOutput *output;
    u8 *state;
    ShipPartyPlayCardStatus *status;
    ShipPartyPlayCardTable *table;
    s32 cost;
    ShipPartyPlayCardSlot *slots;

    extra = 0;
    card = (ShipPartyPlayCardCard *)(ship_battle_table + slot * 0x3E + 0x3A);
    party = ship_party_record();
    card->cost_10 = party->value_08;
    table = (ShipPartyPlayCardTable *)ship_battle_table;
    block = (ShipPartyPlayCardBlock *)(ship_battle_table + slot * 0x90 + 0x5A4);

    switch (card->kind_00) {
    case 6:
        cost = ((ShipPartyPlayCardActor *)(ship_battle_table + 0x120))[slot].cost_06;
        extra = party_derived_stats[card->byte_03].bonus_06 * 2;
        if (party->value_06 < party->value_08 + cost + extra) {
            extra = party->value_06 - party->value_08 - cost;
        }
        break;
    case 3:
        card->flags_0E |= 2;
        break;
    case 4:
        switch (card->type_05) {
        case 1:
            for (i = slot; i <= card->last_08; i++) {
                ship_record_party_attack(card, i, slot);
            }
            break;
        case 2:
            ship_record_party_attack(card, card->last_08, slot);
            break;
        case 0:
        case 3:
            ship_record_party_attack(card, slot, slot);
            break;
        }
        break;
    case 0:
        ship_roll_run_away(ship_battle_table + slot * 0x90 + slot * 0x10 + 0x134, table->first_20, table->second_24);
        if ((s8)*(ship_battle_table + slot * 0x90 + slot * 0x10 + 0x13B) == 1) {
            ((ShipPartyPlayCardTable *)ship_battle_table)->busy_04 = 2;
            ship_card_play_kind = 2;
        } else {
            card->flags_0E |= 2;
            i = slot;
            while (i < 4) {
                ((ShipPartyPlayCardCard *)(ship_battle_table + i * 0x3E + 0x3A))->kind_00 = 3;
                i++;
            }
        }
        break;
    case 1:
    case 2:
    case 5:
    case 7:
        output = &block->outputs_10[slot];
        output->state_07 = 1;
        output->byte_00 = card->kind_00;
        output->byte_01 = card->byte_01;
        output->byte_02 = card->slot_02;
        output->byte_03 = card->byte_03;
        output->byte_04 = card->type_05;
        output->byte_05 = card->index_06;
        output->byte_06 = card->byte_09;
        output->value_08 = card->value_0C;
        output->value_0A = card->value_14;

        state = ship_battle_table;
        status = (ShipPartyPlayCardStatus *)(state + 0x2C);
        if (status[slot].state_00 == 1) {
            limit = (s32)ship_route_entry->limit_34;
        } else {
            limit = (s32)ship_route_entry->limit_38;
        }

        switch (card->kind_00) {
        case 5:
            ((ShipPartyPlayCardActor *)(ship_battle_table + 0x120))[slot].cost_06 -= magic_records[card->value_0C].cost_28;
            party->uses_1D4[card->slot_02].count_00--;
            if ((limit & 2) && (magic_records[card->value_0C].kind_26 == 0x6A ||
                                magic_records[card->value_0C].kind_26 == 0x6B ||
                                magic_records[card->value_0C].kind_26 == 0x74)) {
                output->state_07 = 4;
            } else if (((ShipPartyPlayCardTable *)ship_battle_table)->flags_2A & 4) {
                if (magic_records[card->value_0C].flag_24 == 0) {
                    output->state_07 = 0;
                }
            } else if (((ShipPartyPlayCardTable *)ship_battle_table)->flags_00 & 8) {
                output->state_07 = 0;
            } else {
                if (((ShipPartyPlayCardStatus *)(ship_battle_table + 0x2C))[slot].value_08 == 0xFF) {
                    output->state_07 = 0;
                }
            }
            break;
        case 1: {
            s32 index = output->value_08 - 0x1E0;
            if (ship_item_records[index].chance_14 > game_rand() % 100) {
                slots = party->spells_14E;
                i = 0;
                do {
                    if (card->value_0C == slots[i].id_00) {
                        slots[i].count_02--;
                        if (slots[i].count_02 <= 0) {
                            slots[i].id_00 = -1;
                        }
                        break;
                    }
                    i++;
                } while (i < 0x1E);
            }
            if ((limit & 2) && (ship_item_records[index].kind_12 == 0x6A ||
                                ship_item_records[index].kind_12 == 0x6B ||
                                ship_item_records[index].kind_12 == 0x74)) {
                output->state_07 = 4;
            }
            break;
        }
        case 2: {
            s32 index = output->value_08 - 0xF0;
            if (item_records[index].chance_14 > game_rand() % 100) {
                slots = party->items_00E;
                i = 0;
                do {
                    if (card->value_0C == slots[i].id_00) {
                        slots[i].count_02--;
                        if (slots[i].count_02 <= 0) {
                            slots[i].id_00 = -1;
                        }
                        break;
                    }
                    i++;
                } while (i < 0x50);
            }
            break;
        }
        case 7:
            ((ShipPartyPlayCardActor *)(ship_battle_table + 0x120))[slot].cost_06 -= (s32)crew_records[card->value_0C].cost_17;
            ((ShipPartyPlayCardTable *)ship_battle_table)->first_20->flags_5C |= 1 << card->value_0C;
            break;
        }
        break;
    }

    if (((ShipPartyPlayCardTable *)ship_battle_table)->flags_29 & 0x20) {
        ((ShipPartyPlayCardActor *)(ship_battle_table + 0x120))[slot].cost_06 /= 2;
    }
    ((ShipPartyPlayCardActor *)(ship_battle_table + 0x120))[slot].cost_06 += extra;
    ((ShipPartyPlayCardCard *)(ship_battle_table + 0x3A))[slot].value_12 =
        ((ShipPartyPlayCardCard *)(ship_battle_table + 0x3A))[slot].cost_10;
    for (i = 0; i < 8; i++) {
        ship_command_records_process_64_75(&block->outputs_10[i], slot);
        block->total_0C += block->outputs_10[i].value_0C;
    }
}
