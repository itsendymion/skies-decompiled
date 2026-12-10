typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80147600Card {
    s8 kind_00;
    s8 side_01;
    u8 pad_02[5];
    u8 playable_07;
    s16 id_08;
} Fn80147600Card;

typedef struct Fn80147600Player {
    u8 pad_00[0x24];
    s16 pool_24;
    s16 reserve_26;
    u8 pad_28[0x2A];
    s16 last_52;
    s16 blocked_54;
} Fn80147600Player;

typedef struct Fn80147600Table {
    s16 flags_00;
    s16 flags_02;
    u8 pad_04[0x1C];
    Fn80147600Player *first_20;
    Fn80147600Player *second_24;
} Fn80147600Table;

typedef struct Fn80147600Spell {
    u8 pad_00[0x13];
    s8 cost_13;
    u8 pad_14[0x10];
} Fn80147600Spell;

extern Fn80147600Table *ship_battle_table;
extern u8 magic_records[];
extern Fn80147600Spell ship_item_records[];

void ship_card_apply_pool_doubling(Fn80147600Card *card)
{
    Fn80147600Player *player;
    s16 *flags;
    s32 index;

    if (card->side_01 == 0) {
        player = ship_battle_table->first_20;
        flags = &ship_battle_table->flags_00;
    } else {
        player = ship_battle_table->second_24;
        flags = &ship_battle_table->flags_02;
    }
    if (*flags & 4) {
        card->playable_07 = 0;
        return;
    }
    switch (card->kind_00) {
    case 5:
        if (player->blocked_54 > 0) {
            card->playable_07 = 0;
            return;
        }
        if (player->last_52 > (s8)magic_records[card->id_08 * 0x30 + 0x29]) {
            card->playable_07 = 0;
            return;
        }
        if (player->reserve_26 <= 0) {
            player->reserve_26 = player->pool_24;
            player->pool_24 = player->pool_24 + player->reserve_26;
        }
        card->playable_07 = 1;
        player->last_52 = (s8)magic_records[card->id_08 * 0x30 + 0x29];
        *flags |= 2;
        return;
    case 1:
        index = card->id_08 - 0x1E0;
        if (player->blocked_54 > 0) {
            card->playable_07 = 0;
            return;
        }
        if (player->last_52 > ship_item_records[index].cost_13) {
            card->playable_07 = 0;
            return;
        }
        if (player->reserve_26 <= 0) {
            player->reserve_26 = player->pool_24;
            player->pool_24 = player->pool_24 + player->reserve_26;
        }
        player->last_52 = ship_item_records[index].cost_13;
        *flags |= 2;
        card->playable_07 = 1;
        return;
    case 2:
    case 7:
        break;
    }
}
