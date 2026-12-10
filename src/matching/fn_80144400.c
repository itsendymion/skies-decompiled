typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80144400Card {
    s8 kind_00;
    u8 byte_01;
    s8 slot_02;
    u8 byte_03;
    u8 pad_04;
    u8 type_05;
    s16 index_06;
    s8 last_08;
    s8 kind_09;
    u8 pad_0A[2];
    s16 id_0C;
    u8 pad_0E[6];
    s16 cost_14;
} Fn80144400Card;

typedef struct Fn80144400Seed {
    s8 kind_00;
    s8 slot_01;
    s8 index_02;
    s8 id_03;
    s8 last_04;
} Fn80144400Seed;

typedef struct Fn80144400SeedTable {
    u8 pad_00[0x14];
    Fn80144400Seed seeds_14[4];
} Fn80144400SeedTable;

typedef struct Fn80144400SlotTable {
    u8 pad_000[0x328];
    u8 values_328[0x16A0 - 0x328];
} Fn80144400SlotTable;

typedef struct Fn80144400Unit {
    u8 type_00;
    u8 kind_01;
    u8 pad_02[0x20];
} Fn80144400Unit;

typedef struct Fn80144400Gauge {
    u8 pad_00[0x74];
    Fn80144400Unit units_74[5];
} Fn80144400Gauge;

typedef struct Fn80144400Block {
    u32 words_00[4];
} Fn80144400Block;

typedef struct Fn80144400Record {
    u8 pad_00[8];
    u32 value_08;
    u32 value_0C;
    Fn80144400Block blocks_10[8];
} Fn80144400Record;

typedef struct Fn80144400Game {
    u8 pad_00[0x20];
    Fn80144400Gauge *player_20;
    u8 pad_24[4];
    s8 count_28;
    u8 pad_29[0x124 - 0x29];
    Fn80144400Record records_124[8];
} Fn80144400Game;

typedef struct Fn80144400Slot {
    s16 id_00;
    s8 count_02;
    u8 pad_03;
} Fn80144400Slot;

typedef struct Fn80144400Party {
    u8 pad_000[0x0E];
    Fn80144400Slot items_00E[0x50];
    Fn80144400Slot spells_14E[0x1E];
} Fn80144400Party;

typedef struct Fn80144400Weapon {
    u8 pad_00[0x11];
    u8 kind_11;
    u8 pad_12[0x14];
    s16 cost_26;
    u8 pad_28[8];
} Fn80144400Weapon;

typedef struct Fn80144400Item {
    u8 pad_00[0x12];
    s8 cost_12;
    u8 pad_13[0x0B];
    u8 kind_1E;
    u8 pad_1F[5];
} Fn80144400Item;

typedef struct Fn80144400Spell {
    u8 pad_00[0x12];
    u8 cost_12;
    u8 pad_13[0x0B];
    u8 kind_1E;
    u8 pad_1F[5];
} Fn80144400Spell;

typedef struct Fn80144400Special {
    u8 pad_00[0x16];
    s8 cost_16;
    u8 pad_17[7];
    u8 kind_1E;
    u8 pad_1F[5];
} Fn80144400Special;

extern Fn80144400Game *ship_battle_table;
extern Fn80144400SeedTable ship_command_window;
extern Fn80144400SlotTable game_progress;
extern const Fn80144400Weapon magic_records[];
extern const Fn80144400Spell ship_item_records[];
extern const Fn80144400Item item_records[];
extern const Fn80144400Special crew_records[];

extern Fn80144400Party *ship_party_record(void);
extern void words_clear_block(void *block, s32 size);

void ship_deal_next_card(Fn80144400Card *card, s32 slot)
{
    Fn80144400Party *party;
    s32 i;
    Fn80144400Record *record;
    s32 count;
    const Fn80144400Spell *spell;
    const Fn80144400Item *item;

    party = ship_party_record();
    card->kind_00 = ship_command_window.seeds_14[slot].kind_00;
    card->byte_01 = 0;
    card->slot_02 = ship_command_window.seeds_14[slot].slot_01;
    card->byte_03 = game_progress.values_328[card->slot_02];
    card->index_06 = ship_command_window.seeds_14[slot].index_02;
    card->id_0C = ship_command_window.seeds_14[slot].id_03;
    card->last_08 = ship_command_window.seeds_14[slot].last_04;
    card->type_05 = ship_battle_table->player_20->units_74[card->index_06].type_00;
    card->cost_14 = 0;

    record = &ship_battle_table->records_124[slot];
    count = ship_battle_table->count_28;
    for (i = 0; i < count; i++) {
        record->blocks_10[i] = record->blocks_10[i + count];
        words_clear_block(&record->blocks_10[i + count], sizeof(Fn80144400Block));
    }
    record->value_08 = 0;
    record->value_0C = 0;

    switch (card->kind_00) {
    case 0:
    case 3:
        break;
    case 4:
        card->kind_09 = ship_battle_table->player_20->units_74[card->index_06].kind_01;
        card->cost_14 = 0x6B;
        break;
    case 5:
        card->kind_09 = magic_records[card->id_0C].kind_11;
        card->cost_14 = magic_records[card->id_0C].cost_26;
        break;
    case 1:
        card->id_0C = party->spells_14E[card->index_06].id_00;
        spell = ship_item_records;
        spell += card->id_0C - 0x1E0;
        card->kind_09 = spell->kind_1E;
        card->cost_14 = spell->cost_12;
        break;
    case 2:
        card->id_0C = party->items_00E[card->index_06].id_00;
        item = item_records;
        item += card->id_0C - 0xF0;
        card->kind_09 = item->kind_1E;
        card->cost_14 = item->cost_12;
        break;
    case 7:
        card->id_0C = card->index_06;
        card->kind_09 = crew_records[card->id_0C].kind_1E;
        card->cost_14 = crew_records[card->id_0C].cost_16;
        break;
    default:
        card->kind_09 = 6;
        break;
    }
}
