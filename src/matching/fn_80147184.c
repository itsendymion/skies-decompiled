typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipCardApplySpiritCostPlayer {
    u8 pad_00[0x1C];
    s16 hp_1C;
    s16 hpBoost_1E;
    u8 pad_20[0x30];
    s16 spirit_50;
    u8 pad_52[2];
    s16 lock_54;
    u8 pad_56[0x20];
    s16 attack_76;
    s16 attackBoost_78;
    u8 pad_7A[0x1E];
    s16 defense_98;
    s16 defenseBoost_9A;
    u8 pad_9C[0x1E];
    s16 magic_BA;
    s16 magicBoost_BC;
    u8 pad_BE[0x1E];
    s16 speed_DC;
    s16 speedBoost_DE;
    u8 pad_E0[0x1E];
    s16 luck_FE;
    s16 luckBoost_100;
} ShipCardApplySpiritCostPlayer;

typedef struct ShipCardApplySpiritCostGame {
    s16 flags_00;
    s16 flags_02;
    u8 pad_04[0x1C];
    ShipCardApplySpiritCostPlayer *first_20;
    ShipCardApplySpiritCostPlayer *second_24;
} ShipCardApplySpiritCostGame;

extern ShipCardApplySpiritCostGame *ship_battle_table;
extern s8 magic_records[];
extern s8 ship_item_records[];
extern s8 crew_records[];

static inline void fn_80147184_boost(ShipCardApplySpiritCostPlayer *player)
{
    player->hpBoost_1E = player->hp_1C / 2;
    player->hp_1C = player->hp_1C + player->hpBoost_1E;
    player->attackBoost_78 = player->attack_76 / 2;
    player->attack_76 = player->attack_76 + player->attackBoost_78;
    player->defenseBoost_9A = player->defense_98 / 2;
    player->defense_98 = player->defense_98 + player->defenseBoost_9A;
    player->magicBoost_BC = player->magic_BA / 2;
    player->magic_BA = player->magic_BA + player->magicBoost_BC;
    player->speedBoost_DE = player->speed_DC / 2;
    player->speed_DC = player->speed_DC + player->speedBoost_DE;
    player->luckBoost_100 = player->luck_FE / 2;
    player->luck_FE = player->luck_FE + player->luckBoost_100;
}

void ship_card_apply_spirit_cost(s8 *card)
{
    ShipCardApplySpiritCostPlayer *player;
    s16 *flags;
    s32 item;

    if (card[1] == 0) {
        player = ship_battle_table->first_20;
        flags = &ship_battle_table->flags_00;
    } else {
        player = ship_battle_table->second_24;
        flags = &ship_battle_table->flags_02;
    }
    if (*flags & 4) {
        card[7] = 0;
        return;
    }
    switch (card[0]) {
    case 2:
        break;
    case 5:
        if (player->lock_54 > 0) {
            card[7] = 0;
            return;
        }
        if (player->spirit_50 > magic_records[*(s16 *)(card + 8) * 0x30 + 0x29]) {
            card[7] = 0;
            return;
        }
        if (player->spirit_50 == 0) {
            fn_80147184_boost(player);
        }
        player->spirit_50 = magic_records[*(s16 *)(card + 8) * 0x30 + 0x29];
        *flags |= 1;
        card[7] = 1;
        return;
    case 1:
        item = *(s16 *)(card + 8) - 0x1E0;
        if (player->lock_54 > 0) {
            card[7] = 0;
            return;
        }
        if (player->spirit_50 > ship_item_records[item * 0x24 + 0x13]) {
            card[7] = 0;
            return;
        }
        if (player->spirit_50 == 0) {
            fn_80147184_boost(player);
        }
        player->spirit_50 = ship_item_records[item * 0x24 + 0x13];
        *flags |= 1;
        card[7] = 1;
        return;
    case 7:
        if (player->lock_54 > 0) {
            card[7] = 0;
            return;
        }
        if (player->spirit_50 > crew_records[*(s16 *)(card + 8) * 0x24 + 0x18]) {
            card[7] = 0;
            return;
        }
        if (player->spirit_50 == 0) {
            fn_80147184_boost(player);
        }
        player->spirit_50 = crew_records[*(s16 *)(card + 8) * 0x24 + 0x18];
        *flags |= 1;
        card[7] = 1;
        return;
    }
}
